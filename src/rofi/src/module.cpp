#include <rofi/module.hpp>
namespace rofi
{

void Module::makeNodeTree()
{
    for (auto &voxel: parts->getVoxels())
    {
        auto voxel_node = voxel->getNode();
        if (voxel_node != node)
            node->addChild(voxel_node);
    }

    for (auto &connector : parts->getConnections())
        node->addChild(connector->getNode());
}

Module::Module(voxel_graph_ptr _parts, std::string &_name, std::string &_type)
: parts{_parts}, name{_name}, type{_type}
{
    ASSUMPTION(!_parts->getVoxels().empty());
    node = _parts->getVoxels().front()->getNode();

    makeNodeTree();
}

}
