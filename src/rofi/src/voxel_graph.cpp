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

void VoxelGraph::removeVoxel(voxel_ptr voxel)
{
    ASSUMPTION(std::find(voxels.begin(), voxels.end(), voxel) != voxels.end());
    voxels.erase(std::find(voxels.begin(), voxels.end(), voxel));
}

void VoxelGraph::removeConnector(connector_ptr connector)
{
    ASSUMPTION(std::find(connections.begin(), connections.end(), connector) != connections.end());
    connections.erase(std::find(connections.begin(), connections.end(), connector));
}

void VoxelGraph::join(connector_ptr connector, glm::vec3 local_direction, voxel_ptr voxel)
{
    ASSUMPTION(std::find(connections.begin(), connections.end(), connector) != connections.end());
    ASSUMPTION(std::find(voxels.begin(), voxels.end(), voxel) != voxels.end());

    auto s = vec_to_enum(local_direction);
    connector->connectVoxel(s, voxel);
    voxel->connectConnection(s, connector);
}

// void VoxelGraph::join(connector_ptr connector, voxel_ptr fst_voxel, voxel_ptr snd_voxel)
// {
// }

void VoxelGraph::disjoin(glm::vec3 direction, voxel_ptr voxel)
{
    auto s = vec_to_enum(direction);

    ASSUMPTION(std::find(voxels.begin(), voxels.end(), voxel) != voxels.end());
    ASSUMPTION(voxel->getConnections().contains(s));

    auto connector = voxel->getConnections().find(s)->second.lock();

    ASSUMPTION(std::find(connections.begin(), connections.end(), connector) != connections.end());

    connector->disconnectVoxel(voxel);
    voxel->disconnectConnection(s);
}

void VoxelGraph::disjoin(connector_ptr connector, voxel_ptr voxel) 
{
    ASSUMPTION(std::find(connections.begin(), connections.end(), connector) != connections.end());
    ASSUMPTION(std::find(voxels.begin(), voxels.end(), voxel) != voxels.end());

    connector->disconnectVoxel(voxel);
    voxel->disconnectConnection(connector);
}

void VoxelGraph::disjoinAll(voxel_ptr voxel)
{
    ASSUMPTION(std::find(voxels.begin(), voxels.end(), voxel) != voxels.end());

    for (auto [key, val] : voxel->getConnections())
    {
        val.lock()->disconnectVoxel(voxel);
        // TO DO: if no connections exist remove connector from scene (except Open)
    }

    // voxel->disconnectAll();
}

void VoxelGraph::disjoinAll(connector_ptr connector)
{
    ASSUMPTION(std::find(connections.begin(), connections.end(), connector) != connections.end());

    /* REMOVES THE CONNECTOR ENTRIES IN ASSOCIATED VOXELS*/
    if (!connector->getConnection().first.expired())
        connector->getConnection().first.lock()->disconnectConnection(connector);
    if (!connector->getConnection().second.expired())
        connector->getConnection().second.lock()->disconnectConnection(connector);

    // connector->disconnectAll();
}
// void VoxelGraph::disjoin(connector_ptr connector, voxel_ptr fst_voxel, voxel_ptr snd_voxel)
// {
// }

}
