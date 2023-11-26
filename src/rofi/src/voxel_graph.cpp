#include <rofi/voxel_graph.hpp>

#include <algorithm>

namespace rofi
{

void VoxelGraph::join(connector_ptr connector, side s, voxel_ptr voxel)
{
    ASSUMPTION(std::find(connections.begin(), connections.end(), connector) != connections.end());
    ASSUMPTION(std::find(voxels.begin(), voxels.end(), voxel) != voxels.end());

    connector->connectVoxel(s, voxel);
    voxel->connectConnection(s, connector);
}

bool VoxelGraph::cellAvailable(glm::vec3 position)
{
    for (auto &voxel : voxels)
    {
        if (position == voxel->getFrame()->getPosition())
            return false;
    }
    return true;
}

voxel_ptr VoxelGraph::getVoxelAtPosition(glm::vec3 position)
{
    for (auto &voxel : voxels)
    {
        if (position == voxel->getFrame()->getPosition())
        return voxel;
    }
    return nullptr;
}

voxel_ptr VoxelGraph::addVoxel(frame_ptr frame)
{
    voxels.emplace_back(std::make_shared<Voxel>(frame));
    return voxels.back();
}

connector_ptr VoxelGraph::addConnector(frame_ptr frame, connector_type t)
{
    using enum connector_type;
    ASSUMPTION(t == fixed || t == open);
    switch(t)
    {
        case fixed:
            connections.emplace_back(std::make_shared<FixedConnector>(frame));
            break;
        case open:
            connections.emplace_back(std::make_shared<OpenConnector>(frame));
            break;   
    }
    return connections.back();
}

connector_ptr VoxelGraph::addConnector(frame_ptr frame, enum class connector_type t, glm::vec3 rotation_axis)
{
    using enum connector_type;
    ASSUMPTION(t == shared_rotation);

    connections.emplace_back(std::make_shared<SharedRotationConnector>(frame, rotation_axis));

    return connections.back();
}

connector_ptr VoxelGraph::addConnector(frame_ptr frame, enum class connector_type t, glm::vec3 rotation_axis, bool is_head)
{
    using enum connector_type;
    ASSUMPTION(t == rotation);

    connections.emplace_back(std::make_shared<RotationConnector>(frame, rotation_axis, is_head));

    return connections.back();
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
    voxel->connectConnection(s, connector);
    connector->connectVoxel(s, voxel);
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

    for (auto it = voxel->getConnections().begin()
         ; it != voxel->getConnections().end()
         ; it = voxel->getConnections().begin())
    {
        disjoin(it->second.lock(), voxel);
    }     
}

void VoxelGraph::disjoinAll(connector_ptr connector)
{
    ASSUMPTION(std::find(connections.begin(), connections.end(), connector) != connections.end());

    /* REMOVES THE CONNECTOR ENTRIES IN ASSOCIATED VOXELS*/
    if (!connector->getConnection().first.expired())
        disjoin(connector, connector->getConnection().first.lock());
    if (!connector->getConnection().second.expired())
        disjoin(connector, connector->getConnection().second.lock());
}

// void VoxelGraph::disjoin(connector_ptr connector, voxel_ptr fst_voxel, voxel_ptr snd_voxel)
// {
// }

void VoxelGraph::joinImplicit()
{
    for (auto con : connections)
    {
        if (con->isFull())
            continue;

        for (auto voxel : voxels)
        {
            if (side s = in_proximity(con, voxel); s != side::undefined
                && !voxel->getConnections().contains(s)
                && voxel->slotCompatible(s, con->getType()))
                join(con, s, voxel);
        }
    }
}

enum class side in_proximity(connector_ptr connector, voxel_ptr voxel)
{   
    // TO DO: adjust for rotations
    auto con_position = connector->getFrame()->getPosition();
    auto voxel_position = voxel->getFrame()->getPosition();

    using enum side;

    if (glm::distance(con_position, voxel_position) > 0.5f)
        return undefined;

    auto diff = con_position - voxel_position;

    if (diff == glm::vec3(0.5f, 0.0f, 0.0f))
        return x_pos;
    if (diff == glm::vec3(-0.5f, 0.0f, 0.0f))
        return x_neg;
    if (diff == glm::vec3(0.0f, 0.5f, 0.0f))
        return y_pos;
    if (diff == glm::vec3(0.0f, -0.5f, 0.0f))
        return y_neg;
    if (diff == glm::vec3(0.0f, 0.0f, 0.5f))
        return z_pos;
    if (diff == glm::vec3(0.0f, 0.0f, -0.5f))
        return z_neg;

    ASSUMPTION(false);
    return undefined;
}

}
