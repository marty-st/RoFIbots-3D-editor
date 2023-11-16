#include <edit/editor.hpp>
#include <algo/raycast.hpp>
#include <gfx/shapes.hpp>

#include <iostream>

namespace edit
{

void Editor::doObjectAction(scene_ptr scene, ctrlhub_ptr controls)
{
    switch (control_state)
    {
        case state::select:
            selectObject(scene, controls);
            break;
        case state::move:
            moveObject(scene, controls);
            break;
        case state::rotate:
            rotateObject(scene, controls);
            break;
        case state::plus:
            addObject(scene, controls);
            break;
        default:
            break;
    }

    if (keyboard.just_pressed().contains("Q"))
        addConnector(scene);

    if (keyboard.just_pressed().contains("E"))
        addVoxel(scene);

    if (keyboard.down().contains("LeftShift") && keyboard.just_pressed().contains("Q"))
        removeConnector(scene);

    if (keyboard.down().contains("LeftShift") && keyboard.just_pressed().contains("E"))
        removeVoxel(scene);
    
}

void Editor::changeOrthoCamAxes(scene_ptr scene, ctrlhub_ptr controls)
{
    if (!keyboard.just_pressed().contains("I") 
        && !keyboard.just_pressed().contains("K") 
        && !keyboard.just_pressed().contains("L") )
        return;

    // glm::vec3 cam_levels = build_level.getAll();
    glm::vec3 cam_levels = controls->getActiveCamCtrl()->getTarget();
    std::array<glm::quat, 3> rotations = { glm::angleAxis(glm::radians(-90.0f), glm::vec3(0.0f, 1.0f, 0.0f)), // L(x-depth)
                                           glm::angleAxis(glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f)), // I (y-depth) // FIX - breaks things
                                           glm::angleAxis(glm::radians(180.0f), glm::vec3(0.0f, 1.0f, 0.0f))  }; // K (z-depth)

    std::array<glm::quat, 3> grid_rotations = {glm::angleAxis(glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f)) * glm::angleAxis(glm::radians(-90.0f), glm::vec3(0.0f, 1.0f, 0.0f)), // L(x-depth)
                                                glm::quat(), // I (y-depth)
                                                glm::angleAxis(glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f))  }; // K (z-depth)
    std::uint8_t new_active = 0;

    if (keyboard.just_pressed().contains("I"))
        new_active = 1;

    if (keyboard.just_pressed().contains("K"))
        new_active = 2;

    if (keyboard.just_pressed().contains("L"))
        new_active = 0;

    // cam_levels[new_active] += new_active == 1 ? 5.0f : -5.0f; // +5 for up-down, else -5 
    // build_level.setActiveIndex(new_active);
    controls->getActiveCamCtrl()->setRotation(rotations[new_active]);
    // controls->getActiveCamCtrl()->setPos(cam_levels[0], cam_levels[1], cam_levels[2]);
    // controls->getActiveCamCtrl()->setTarget()

    // adjustGridRotation(scene, controls, grid_rotations[new_active]);

}
void Editor::changeLevel(scene_ptr scene, ctrlhub_ptr controls) // Unused & incorrect
{
    auto prev_build_level = build_level;
    if (keyboard.just_pressed().contains("P"))
        ++build_level;
        
    if (keyboard.just_pressed().contains("O"))
        --build_level;

    // adjustGridPosition(scene, controls, build_level - prev_build_level);
}

void Editor::adjustGridPosition(scene_ptr scene, ctrlhub_ptr controls, glm::vec3 position)
{
    auto prev_active_object = controls->getActiveObjCtrl()->getFrame();
    controls->bindObject(scene->getGrid()->getFrame());
    controls->getActiveObjCtrl()->translate(position);
    controls->bindObject(prev_active_object);
}

void Editor::adjustGridRotation(scene_ptr scene, ctrlhub_ptr controls, glm::quat rotation)
{
    auto prev_active_object = controls->getActiveObjCtrl()->getFrame();
    controls->bindObject(scene->getGrid()->getFrame());
    controls->getActiveObjCtrl()->setRotation(rotation);
    controls->bindObject(prev_active_object);
}

bool Editor::isVoxel(node_ptr selection) const
{
    for (auto object : selection->getObjects())
    {
        auto obj = dynamic_pointer_cast<rofi::Voxel>(object);
        if (obj)
            return true;
    }
    return false;
}
bool Editor::isConnector(node_ptr selection) const
{
    for (auto object : selection->getObjects())
    {
        auto obj = dynamic_pointer_cast<rofi::Connector>(object);
        if (obj)
            return true;
    }
    return false;
}

voxel_ptr Editor::getVoxel(node_ptr selection)
{
    for (auto object : selection->getObjects())
    {
        auto obj = dynamic_pointer_cast<rofi::Voxel>(object);
        if (obj)
            return obj;
    }
    ASSUMPTION(false);
    return nullptr;
}

connector_ptr Editor::getConnector(node_ptr selection)
{
    for (auto object : selection->getObjects())
    {
        auto obj = dynamic_pointer_cast<rofi::Connector>(object);
        if(!obj)
            continue;
        auto fcon = dynamic_pointer_cast<rofi::FixedConnector>(obj);
        if(fcon)
            return fcon;
        auto ocon = dynamic_pointer_cast<rofi::OpenConnector>(obj);
        if(ocon)
            return ocon;
        auto rcon = dynamic_pointer_cast<rofi::RotationConnector>(obj);
        if(rcon)
            return rcon;
        auto scon = dynamic_pointer_cast<rofi::SharedRotationConnector>(obj);
        if(scon)
            return scon;
    }
    ASSUMPTION(false);
    return nullptr;
}

void Editor::selectObject(scene_ptr scene, ctrlhub_ptr controls)
{
    if (!mouse.just_released().contains("MouseLeft"))
        return;

    auto [ ray_position, ray_direction ] = get_pick_ray(scene, mouse, window);

    auto [ hit_coord, nearest_node ] = find_intersection(scene->getScene(), ray_position, ray_direction);

    /* VISUAL REPRESENTATION OF RAY */
    // scene->addRay(ray_position, hit_coord);

    scene->manageSelection(nearest_node);
    scene->manageHighlight(hit_coord, nearest_node); 
}

void Editor::rotateObject(scene_ptr scene, ctrlhub_ptr controls)
{
    if (!scene->getSelection())
        return;
    auto controller = controls->getActiveObjCtrl();
    controller->setup(timer.dt(), scene->getSelection()->getFrame());
    controller->mouseRotate(mouse);
}

void Editor::moveObject(scene_ptr scene, ctrlhub_ptr controls)
{
    if(!scene->getSelection())
        return;

    // Mouse held down with init. click not on object
    if (!object_moving && !mouse.just_pressed().contains("MouseLeft")) 
        return;

    // User stopped movement
    if (object_moving && !mouse.down().contains("MouseLeft"))
    {
        object_moving = false;
        return;
    }

    auto [ ray_position, ray_direction ] = get_pick_ray(scene, mouse, window);

    // Initial click not onto the selected object
    if (!object_moving && find_intersection(scene->getScene(), ray_position, ray_direction).second != scene->getSelection()) 
        return;

    /* Controller setup */
    auto controller = controls->getActiveObjCtrl();
    controller->setup(timer.dt(), scene->getSelection()->getFrame());

    if (keyboard.down().contains("LeftShift"))
        controller->mouseElevationMove(ray_position, ray_direction, 
                                         scene->getActiveCameras()[0].lock()->getFrame()->getRotation(), 
                                         prev_plane_intersect, object_moving);
    else
        controller->mouseHorizontalMove(ray_position, ray_direction, prev_plane_intersect, object_moving);
}

void Editor::addObject(scene_ptr scene, ctrlhub_ptr controls)
{
    if (!scene->getSelection() || !(mouse.just_released().contains("MouseLeft") || mouse.down().contains("MouseLeft")))
        return;

    glm::vec3 position = scene->getSelection()->getFrame()->getPosition();
    glm::quat rotation = scene->getSelection()->getFrame()->getRotation();
    glm::vec3 scale = scene->getSelection()->getFrame()->getScale();

    auto [ ray_position , ray_direction ] = get_pick_ray(scene, mouse, window);

    bool cam_is_perspective = scene->getActiveCameras()[0].lock()->isPerspective();
    float distance = cam_is_perspective
                     ? glm::length(ray_position - position)
                     : 1.0f;
    
    auto new_item_pos = ray_position + distance * ray_direction;

    if (!cam_is_perspective)
        new_item_pos[build_level.getActiveIndex()] = build_level.getActive();

    Frame new_item_frame(new_item_pos, rotation, scale);
    Node selection_copy(std::make_shared<Frame>(new_item_frame));

    // TO DO: rewrite ifs in this method - ugly
    if ((!scene->getPreAddAABB() && mouse.down().contains("MouseLeft"))
        || mouse.just_released().contains("MouseLeft"))
    {    
        for (auto &object : scene->getSelection()->getObjects())
            selection_copy.addObject(object);   
    }

    if (!scene->getPreAddAABB() && mouse.down().contains("MouseLeft"))
        scene->addPreAddAABB(std::make_shared<Node>(std::move(selection_copy)), new_item_frame);
    else if (mouse.down().contains("MouseLeft"))
        scene->getPreAddAABB()->setFrame(std::make_shared<Frame>(new_item_frame));
    else if (mouse.just_released().contains("MouseLeft"))
    {
        scene->addNode(std::move(selection_copy));
        scene->setSelection(scene->getScene().back());
        scene->manageSelection(scene->getSelection());

        scene->removeNode(scene->getPreAddAABB());
        scene->setPreAddAABB(nullptr);
    }
}

/* ------------ */
/* ROFI OBJECTS */
/* ------------ */

void Editor::addConnector(scene_ptr scene)
{
    if (!checkConnectorRequest(scene))
        return;

    auto new_item_frame = createConnectorFrame(scene);
    auto node = scene->addNode(new_item_frame);

    addConnectorMesh(scene, node);
    auto connector = createConnector(scene, node);

    auto voxel = getVoxel(scene->getSelection());
    voxel_graph->join(connector, scene->getHighlightDirection(), voxel);

    scene->manageSelection(node);
    scene->manageHighlight(glm::vec3(), nullptr);
}

bool Editor::checkConnectorRequest(scene_ptr scene)
{
    if (!scene->getHighlight())
        return false;

    if (!isVoxel(scene->getSelection()))
    {
        std::cout << "To add a connector, you must select a voxel to add it to." << std::endl;
        return false;
    }

    auto voxel = getVoxel(scene->getSelection());
    if (voxel->isConnectedAt(scene->getHighlightDirection()))
    {
        std::cout << "Voxel already contains connector in this direction" << std::endl;
        return false;
    }

    return true;
}

frame_ptr Editor::createConnectorFrame(scene_ptr scene)
{
    glm::vec3 position = scene->getSelection()->getFrame()->getPosition() + 
                         scene->getHighlightDirection() * (scene->getSelection()->getFrame()->getScale() / 2.0f);

    position = scene->getSelection()->getFrame()->getRotationMat() * glm::vec4(position, 1.0f);

    // TO DO: add rotations!
    Frame frame(position,  glm::quat(1.0f, 0.0f, 0.0f, 0.0f), glm::vec3(0.2f, 0.2f, 0.2f));
    return std::make_shared<Frame>(frame);
}

void Editor::addConnectorMesh(scene_ptr scene, node_ptr node)
{
    using namespace shapes;
    Mesh connector = Mesh(lit_cube_vertices, lit_cube_indices, lit_cube_normals);
    connector.setColor(glm::vec3(1.0f, 0.0f, 0.0f));
    scene->addMesh(node, connector);
}

connector_ptr Editor::createConnector(scene_ptr scene, node_ptr node) //, connector_type type
{
    using namespace rofi;
    auto connector = voxel_graph->addConnector(node->getFrame(), connector_type::fixed);
    node->addObject(connector);

    return connector;
}

void Editor::addVoxel(scene_ptr scene)
{
    /* INITIAL VOXEL CASE */
    if (voxel_graph->getVoxels().empty())
    {
        addVoxelAtPosition(scene, glm::vec3(0.0f, 0.0f, 0.0f));
        return;
    }
        
    if(!checkVoxelRequest(scene))
        return;
    
    auto connector = getConnector(scene->getSelection());
    if (connector->isFull())
    {
        std::cout << "connector already has 2 connections" << std::endl;
        return;
    }

    /* CHECK IF NEW VOXEL IS BEING ADDED OPPOSITE OF THE OTHER ONE */
    auto other_voxel = connector->getOtherConnection().lock();
    if (!other_voxel->getConnections().contains(rofi::vec_to_enum(scene->getHighlightDirection()))
        || other_voxel->getConnections().find(rofi::vec_to_enum(scene->getHighlightDirection()))->second.lock() != connector)
    {
        std::cout << "Wrong side of the connector selected - not opposite of a voxel" << std::endl;
        return;
    }

    auto new_item_frame = createVoxelFrame(scene, other_voxel);
    auto node = scene->addNode(new_item_frame);

    addVoxelMesh(scene, node);

    auto voxel = createVoxel(scene, node);
    // NOTE: The tiny little '-' very important here
    voxel_graph->join(connector, -scene->getHighlightDirection(), voxel);

    scene->manageSelection(scene->getScene().back());
    scene->manageHighlight(glm::vec3(), nullptr);
}

node_ptr Editor::addVoxelAtPosition(scene_ptr scene, frame_ptr frame)
{
    auto node = scene->addNode(frame);
    addVoxelMesh(scene, node);
    createVoxel(scene, node);
    scene->manageSelection(node);
    return node;
}
node_ptr Editor::addVoxelAtPosition(scene_ptr scene, glm::vec3 position)
{
    return addVoxelAtPosition(scene, std::make_shared<Frame>(position));
}

bool Editor::checkVoxelRequest(scene_ptr scene)
{
    /* CHECK VALID HIGHLIGHT */
    if (!scene->getHighlight())
        return false;

    if (!isConnector(scene->getSelection()))
    {
        std::cout << "To add a voxel, you must select a connector to add it to." << std::endl;
        return false;
    }

    return true;
}

frame_ptr Editor::createVoxelFrame(scene_ptr scene, voxel_ptr other_voxel)
{
    // TO DO: add rotations!
    glm::vec3 position = other_voxel->getFrame()->getPosition() + scene->getHighlightDirection();
    Frame frame(position, glm::quat(1.0f, 0.0f, 0.0f, 0.0f));
    return std::make_shared<Frame>(frame);
}

void Editor::addVoxelMesh(scene_ptr scene, node_ptr node)
{
    using namespace shapes;
    Mesh voxel = Mesh(lit_cube_vertices, lit_cube_indices, lit_cube_normals);
    scene->addMesh(node, voxel);
}

voxel_ptr Editor::createVoxel(scene_ptr scene, node_ptr node)
{
    using namespace rofi;
    auto voxel = voxel_graph->addVoxel(node->getFrame());
    node->addObject(voxel);
    
    return voxel;
}

void Editor::removeConnector(scene_ptr scene)
{
    auto selection = scene->getSelection();
    if (!isConnector(selection))
    {
        std::cout << "Select a connector to remove" << std::endl;
        return;
    }

    /* REMOVE CONNECTOR FROM VOXEL_GRAPH */
    auto connector = getConnector(selection);
    voxel_graph->disjoinAll(connector);
    voxel_graph->removeConnector(connector);

    scene->removeNode(selection);
    scene->manageSelection(nullptr);
    scene->manageHighlight(glm::vec3(), nullptr);
}

void Editor::removeVoxel(scene_ptr scene)
{
    auto selection = scene->getSelection();
    if (!isVoxel(selection))
    {
        std::cout << "Select a voxel to remove" << std::endl;
        return;
    }

    /* REMOVE VOXEL FROM VOXEL_GRAPH */
    auto voxel = getVoxel(selection);
    voxel_graph->disjoinAll(voxel);
    voxel_graph->removeVoxel(voxel);

    seekAndDestroyOrphans(scene);

    scene->removeNode(selection);
    scene->manageSelection(nullptr);
    scene->manageHighlight(glm::vec3(), nullptr);
}

void Editor::seekOrphans(scene_ptr scene,
                         std::vector<node_ptr> &to_remove_nodes, 
                        std::vector<connector_ptr> &to_remove_connectors)
{
    for (auto node : scene->getScene())
    {
        for (auto object : node->getObjects())
        {
            auto con = std::dynamic_pointer_cast<rofi::Connector>(object);
            if (con && con->isStranded())                
            {
                to_remove_nodes.emplace_back(node);
                to_remove_connectors.emplace_back(con);
            }
        }
    }
}

void Editor::destroyOrphans(scene_ptr scene, 
                            const std::vector<node_ptr> &to_remove_nodes, 
                            const std::vector<connector_ptr> &to_remove_connectors)
{
    for (auto node : to_remove_nodes)
        scene->removeNode(node);

    for (auto con : to_remove_connectors)
        voxel_graph->removeConnector(con);
}

void Editor::seekAndDestroyOrphans(scene_ptr scene)
{
    std::vector<node_ptr> to_remove_nodes;
    std::vector<connector_ptr> to_remove_connectors;

    seekOrphans(scene, to_remove_nodes, to_remove_connectors);
    destroyOrphans(scene, to_remove_nodes, to_remove_connectors);
}

}
