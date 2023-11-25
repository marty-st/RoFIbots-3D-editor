#include <rofi/voxel.hpp>

namespace rofi
{

void Voxel::connectConnection(side s, connector_weak_ptr connector)
{
    ASSUMPTION(!connections.contains(s));
    ASSUMPTION(connections.size() < 6);

    // pro rotation pošle empty, což je problem
    auto con_type = connector.lock()->getType();

    ASSUMPTION(slotCompatible(s, con_type));

    restrictSlots(s, connector);

    connections.emplace(s, connector);
}
void Voxel::disconnectConnection(side s)
{
    ASSUMPTION(connections.contains(s));

    releaseSlots(s, getConnectorAt(s).lock()->getType(), getConnectorAt(s));

    connections.erase(s);
}

void Voxel::disconnectConnection(connector_weak_ptr connector)
{
    auto locked_connector = connector.lock();

    auto prev_size = connections.size();

    for (auto it = connections.begin(); it != connections.end(); )
    {
        if (it->second.lock() == locked_connector)
        {
            releaseSlots(it->first, it->second.lock()->getType(), connector);
            it = connections.erase(it);
        }
        else
            ++it;
    }

    ASSUMPTION(connections.size() < prev_size);
}

connector_weak_ptr Voxel::getConnectorAt(side s) const
{
    ASSUMPTION(isConnectedAt(s));
    return connections.find(s)->second;
}

voxel_weak_ptr Voxel::getVoxelAt(side s) const
{
    ASSUMPTION(isConnectedAt(s));
    auto con = getConnectorAt(s).lock();

    if (!con->isFull())
        return con->getOtherConnection();
    else
        return con->getOtherConnection(s);
}

bool Voxel::hasSharedRotation() const
{
    for (auto [key, val] : connections)
    {
        if (std::dynamic_pointer_cast<SharedRotationConnector>(val.lock()))
            return true;
    }
    return false;
}


bool Voxel::slotCompatible(const side s, const connector_type type) const
{
    ASSUMPTION(s != side::undefined);

    return type == connector_type::empty ? false : slots.find(s)->second.find(type)->second;
}

void Voxel::restrictSlots(const side s, connector_weak_ptr connector)
{
    auto locked_con = connector.lock();
    if (std::dynamic_pointer_cast<FixedConnector>(locked_con) 
        || std::dynamic_pointer_cast<OpenConnector>(locked_con) )
        return;

    if (std::dynamic_pointer_cast<SharedRotationConnector>(locked_con))
    {
        for (auto &[side, type_map] : slots)
        {
            if (side != s)
                type_map[shared_rotation] = false;
            if (side != vec_to_enum(-enum_to_vec(s)))
                type_map[rotation] = false;
        }
    }

    if (std::shared_ptr<RotationConnector> rotation_con = std::dynamic_pointer_cast<RotationConnector>(locked_con)
        ; rotation_con)
    {
        ASSUMPTION(rotation_con);
        
        if (!rotation_con->isHead())
            return;

        auto rotation_axis = rotation_con->getRotationAxis();
        ASSUMPTION(rotation_axis != enum_to_vec(s) || -rotation_axis != enum_to_vec(s));
        auto side_under_rotation = glm::cross(enum_to_vec(s), rotation_axis);

        for (auto [type, val] : slots[vec_to_enum(side_under_rotation)])
        {
            val = false;
        }
        for (auto [type, val] : slots[vec_to_enum(-side_under_rotation)])
        {
            val = false;
        }

        for (auto [side, type_map] : slots)
        {
            if (side != s)
                type_map[rotation] = false;
            if (side != vec_to_enum(-enum_to_vec(s)))
                type_map[shared_rotation] = false;
        }
    }
}

void Voxel::releaseSlots(const side s, connector_type type, connector_weak_ptr connector)
{
    auto locked_con = connector.lock();
    if (std::dynamic_pointer_cast<FixedConnector>(locked_con) 
        || std::dynamic_pointer_cast<OpenConnector>(locked_con) )
        return;

    if (std::dynamic_pointer_cast<SharedRotationConnector>(locked_con))
    {
        slots[s][shared_rotation] = true;

        // if shares voxel with Rotation on opposite side
        if(isConnectedAt(-enum_to_vec(s)) 
           && std::dynamic_pointer_cast<RotationConnector>(getConnectorAt(-enum_to_vec(s)).lock()))
            return;

        for (auto &[side, type_map] : slots)
        {
            type_map[shared_rotation] = true;
            type_map[rotation] = true;    
        }
        return;
    }

    auto rotation_con = std::dynamic_pointer_cast<RotationConnector>(locked_con);
    if (!rotation_con)
        return;

    ASSUMPTION(rotation_con);
    
    if (!rotation_con->isHead())
        return;

    auto rotation_axis = rotation_con->getRotationAxis();
    auto side_under_rotation = glm::cross(enum_to_vec(s), rotation_axis);

    for (auto [type, val] : slots[vec_to_enum(side_under_rotation)])
    {
        val = true;
    }
    for (auto [type, val] : slots[vec_to_enum(-side_under_rotation)])
    {
        val = true;
    }

    // if shares voxel with SharedRotation on opposite side
    if(isConnectedAt(-enum_to_vec(s)) 
       && std::dynamic_pointer_cast<SharedRotationConnector>(getConnectorAt(-enum_to_vec(s)).lock()))
        return;

    for (auto [side, type_map] : slots)
    {
        if (side != s)
            type_map[rotation] = true;
        if (side != vec_to_enum(-enum_to_vec(s)))
            type_map[shared_rotation] = true;
    }
}

}