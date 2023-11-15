#include <rofi/voxel.hpp>

namespace rofi
{

void Voxel::connectConnection(side s, connector_weak_ptr connector)
{
    ASSUMPTION(!connections.contains(s));

    connections.emplace(s, connector);
}
void Voxel::disconnectConnection(side s)
{
    ASSUMPTION(connections.contains(s));

    connections.erase(s);
}

void Voxel::disconnectConnection(connector_weak_ptr connector)
{
    for (auto [key, val] : connections)
    {
        if (val.lock() == connector.lock())
            connections.erase(key);
            return;
    }

    ASSUMPTION(false);
}

}