#include <rofi/voxel.hpp>

namespace rofi
{

void Voxel::connectConnection(side s, connector_weak_ptr connector)
{
    ASSUMPTION(!connections.contains(s));
    ASSUMPTION(connections.size() < 6);

    ASSUMPTION(!std::dynamic_pointer_cast<rofi::SharedRotationConnector>(connector.lock()) || !hasSharedRotation());

    connections.emplace(s, connector);
}
void Voxel::disconnectConnection(side s)
{
    ASSUMPTION(connections.contains(s));

    connections.erase(s);
}

void Voxel::disconnectConnection(connector_weak_ptr connector)
{
    auto locked_connector = connector.lock();

    for (auto it = connections.begin(); it != connections.end(); )
    {
        if (it->second.lock() == locked_connector)
            it = connections.erase(it);
        else
            ++it;
    }
}

bool Voxel::hasSharedRotation()
{
    for (auto [key, val] : connections)
    {
        if (std::dynamic_pointer_cast<rofi::SharedRotationConnector>(val.lock()))
            return true;
    }
    return false;
}
}