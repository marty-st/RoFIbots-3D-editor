#include <rofi/voxel.hpp>

namespace rofi
{

void Voxel::connectConnection(side s, connector_weak_ptr connector)
{
    ASSUMPTION(!connections.contains(s));
    ASSUMPTION(connections.size() < 6);

    auto con_type = connector.lock()->getType();

    ASSUMPTION(slotCompatible(s, con_type));

    restrictSlots(s, con_type);

    connections.emplace(s, connector);
}
void Voxel::disconnectConnection(side s)
{
    ASSUMPTION(connections.contains(s));

    releaseSlots(s, getConnectorAt(s).lock()->getType());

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
            releaseSlots(it->first, it->second.lock()->getType());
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
        if (std::dynamic_pointer_cast<rofi::SharedRotationConnector>(val.lock()))
            return true;
    }
    return false;
}
}

bool rofi::Voxel::slotCompatible(const side s, const connector_type type) const
{
    ASSUMPTION(s != side::undefined); 
    return slots.find(s)->second.find(type)->second;
}

void rofi::Voxel::restrictSlots(const side s, const connector_type type)
{
    if (type == fixed || type == open)
        return;

    if (type == shared_rotation)
    {
        for (auto &[side, type_map] : slots)
        {
            if (side != s)
                type_map[shared_rotation] = false;
            if (side != vec_to_enum(-enum_to_vec(s)))
                type_map[rotation] = false;
        }
    }

    // TO DO
    if (type == rotation)
    {
        for (auto [side, type_map] : slots)
        {
            if (side != s)
                type_map[rotation] = false;
            if (side != vec_to_enum(-enum_to_vec(s)))
                type_map[shared_rotation] = false;
        }
    }
}

void rofi::Voxel::releaseSlots(const side s, const connector_type type)
{
    if (type == fixed || type == open)
        return;

    if (type == shared_rotation)
    {
        slots[s][shared_rotation] = true;

        if(isConnectedAt(-enum_to_vec(s)) && getConnectorAt(-enum_to_vec(s)).lock()->getType() == rotation)
            return;

        for (auto &[side, type_map] : slots)
        {
            type_map[shared_rotation] = true;
            type_map[rotation] = true;    
        }
    }

    // TO DO: rotation

}