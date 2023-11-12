#include <rofi/voxel_graph.hpp>

#include <algorithm>

namespace rofi
{

connector_ptr VoxelGraph::addConnectorByType(frame_ptr frame, connector_type t)
{
    using enum connector_type;
    switch(t)
    {
        case fixed:
            connections.emplace_back(std::make_shared<FixedConnector>(frame));
            break;
        case open:
            connections.emplace_back(std::make_shared<OpenConnector>(frame));
            break;
        case rotation:
            connections.emplace_back(std::make_shared<RotationConnector>(frame));
            break;
        case shared_rotation:
            connections.emplace_back(std::make_shared<SharedRotationConnector>(frame));
            break;
        default:
            ASSUMPTION(false);
    }
    return connections.back();
}

voxel_ptr VoxelGraph::addVoxel(frame_ptr frame)
{
    voxels.emplace_back(std::make_shared<Voxel>(frame));
    return voxels.back();
}

connector_ptr VoxelGraph::addConnector(frame_ptr frame, connector_type t)
{
    return addConnectorByType(frame, t);    
}

void VoxelGraph::join(connector_ptr connector, glm::vec3 local_direction, voxel_ptr voxel)
{
    ASSUMPTION(std::find(connections.begin(), connections.end(), connector) != connections.end());
    ASSUMPTION(std::find(voxels.begin(), voxels.end(), voxel) != voxels.end());

    connector->addVoxel(voxel);
    voxel->addConnection(vec_to_enum(local_direction), connector);
}

// void VoxelGraph::join(connector_ptr connector, voxel_ptr fst_voxel, voxel_ptr snd_voxel)
// {
// }

void VoxelGraph::disjoin(glm::vec3 direction, voxel_ptr voxel)
{
    auto s = vec_to_enum(direction);
    auto connector = voxel->getConnections()[s].lock();
    ASSUMPTION(std::find(connections.begin(), connections.end(), connector) != connections.end());
    ASSUMPTION(std::find(voxels.begin(), voxels.end(), voxel) != voxels.end());

    connector->removeVoxel(voxel);
    voxel->removeConnection(s);
}

void VoxelGraph::disjoin(connector_ptr connector, voxel_ptr voxel) 
{
    ASSUMPTION(std::find(connections.begin(), connections.end(), connector) != connections.end());
    ASSUMPTION(std::find(voxels.begin(), voxels.end(), voxel) != voxels.end());

    connector->removeVoxel(voxel);
    voxel->removeConnection(connector);
}

// void VoxelGraph::disjoin(connector_ptr connector, voxel_ptr fst_voxel, voxel_ptr snd_voxel)
// {
// }

}
