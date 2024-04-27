#include <rofi/rofiworld.hpp>

#include <algorithm>
#include <ranges>

namespace rofi
{

module_ptr RofiWorld::getModuleWithNode(const node_ptr node) const
{
    auto result = std::ranges::find_if(modules_map, 
                                [&node] (const auto &pair) { return pair.first->getNode() == node; });

    if (result == modules_map.end())
        return nullptr;
    return result->first;
}

std::vector<module_ptr> RofiWorld::getNeighborModules(module_ptr module) const
{
    std::vector<module_ptr> neighbor_modules;

    for (auto &connector : module->getParts()->getConnections())
    {
        if (!connector->hasModuleLink())
            continue;

        auto opposite_connector = connector->getModuleLink().lock()->getOppositeConnector(connector).lock();
        // FIX not getParent
        neighbor_modules.emplace_back(getModuleWithNode(opposite_connector->getNode()->getParent().lock()));
    }

    return neighbor_modules;
}

std::vector<node_ptr> RofiWorld::getDependentModulesNodes(node_ptr module_node) const
{
    std::vector<node_ptr> module_type_children;
    for (auto child : module_node->getChildren())
    {
        // if child is a component or other scene element
        if (!modules_nodes_set.contains(child))
            continue;
        module_type_children.emplace_back(child);
    }

    return module_type_children;
}

void RofiWorld::addModule(module_ptr module)
{
    voxel_graph->extend(module->getParts());

    modules_map.emplace(module, modules_map.size());
    modules_set.emplace(module);
    modules_nodes_set.emplace(module->getNode());

    addNodeToNodeTree(module->getNode());
}

void RofiWorld::removeModule(module_ptr module)
{
    disconnectModule(module);
    voxel_graph->erase(module->getParts());

    removeNodeFromNodeTree(module->getNode());
    modules_map.erase(module);
    modules_set.erase(module);
    modules_nodes_set.erase(module->getNode());
}

void RofiWorld::rebuildNodeTree(module_ptr module) // NOTE: Maybe could use views if I knew how to.
{
    std::set<module_ptr> found_modules;
    traverseConnectedModules(module, found_modules);
    found_modules.erase(module);

    // Erase all module children in node_tree, children frames are automatically recalculated to world space
    destroyNodeTree(modules_nodes_set, node_tree);
    node_tree.clear();

    // found modules are set as children of selected module, their frame is automatically recalculated into selected module base
    std::vector<node_ptr> found_modules_nodes;
    std::ranges::transform(found_modules, std::back_inserter(found_modules_nodes), [](const auto m) { return m->getNode(); } );
    module->getNode()->extendChildren(found_modules_nodes, true);
    
    // Remaining modules are placed into the tree vector, including the selected module
    std::set<module_ptr> independent_modules;
    std::set_difference(modules_set.begin(), modules_set.end(), found_modules.begin(), found_modules.end(), std::inserter(independent_modules, independent_modules.begin()));

    std::vector<node_ptr> independent_modules_nodes;
    std::ranges::transform(independent_modules, std::back_inserter(independent_modules_nodes), [](const auto m) { return m->getNode(); } ); 
    extendNodeTree(independent_modules_nodes);
}

void RofiWorld::rebuildNodeTree(node_ptr component_node)
{

}

/* PRIVATE */

void RofiWorld::disconnectModule(module_ptr module)
{
    for (auto &connector: module->getParts()->getConnections())
    {
        if (!connector->hasModuleLink())
            continue;

        auto opposite_connector = connector->getModuleLink().lock()->getOppositeConnector(connector).lock();

        voxel_graph->disjoinConnectors(connector, opposite_connector);
    }
}

void RofiWorld::addNodeToNodeTree(node_ptr node)
{
    node_tree.emplace_back(node);
}
void RofiWorld::removeNodeFromNodeTree(const node_ptr node_to_remove)
{
    removeNodeFromNodeTreeRec(node_to_remove, node_tree);
}

void RofiWorld::removeNodeFromNodeTreeRec(const node_ptr node_to_remove, std::vector<node_ptr> &node_tree)
{
    if (node_tree.empty())
        return;

    if (std::erase(node_tree, node_to_remove) != 0)
    {
        auto module_type_children = getDependentModulesNodes(node_to_remove);
        node_to_remove->removeChildren(module_type_children);
        extendNodeTree(module_type_children);
    }

    for (const auto &node : node_tree)
        removeNodeFromNodeTreeRec(node_to_remove, node->getChildren());
}

void RofiWorld::extendNodeTree(const std::vector<node_ptr> &nodes)
{
    node_tree.reserve(node_tree.size() + nodes.size());
    node_tree.insert(node_tree.end(), nodes.begin(), nodes.end());
}

void RofiWorld::traverseConnectedModules(module_ptr module, std::set<module_ptr> &found_modules)
{
    auto module_vg = module->getParts();
    found_modules.emplace(module);

    for (auto &connector : module_vg->getConnections())
    {
        if (!connector->hasModuleLink())
            continue;
        
        auto opposite_connector = connector->getModuleLink().lock()->getOppositeConnector(connector).lock();
        // FIX: Root Parent by mohl dojít do jiného modulu, Parent nemusi byt node modulu v případě hierarchie komponent
        auto parent = opposite_connector->getNode()->getParent().lock();
        auto next_module = getModuleWithNode(parent);

        if (!found_modules.contains(next_module))
            traverseConnectedModules(next_module, found_modules);
    }
}

void RofiWorld::destroyNodeTree(const std::set<node_ptr> &module_set_nodes, std::vector<node_ptr> &node_tree)
{
    for (auto &node : node_tree)
    {
        auto &children = node->getChildren();
        destroyNodeTree(module_set_nodes, children);

        const std::vector<node_ptr> children_to_remove = getDependentModulesNodes(node);
        node->removeChildren(children_to_remove);
    }
}

}