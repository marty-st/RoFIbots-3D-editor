#include <rofi/voxel.hpp>

namespace rofi
{

void Voxel::addConnection(side s, connector_weak_ptr connector)
{
    ASSUMPTION(!connections.contains(s));
    auto con = connector.lock();
    ASSUMPTION(!con->isFull());

    connections.emplace(s, connector);
}
void Voxel::removeConnection(side s)
{
    ASSUMPTION(connections.contains(s));

    connections.erase(s);
}

void Voxel::removeConnection(connector_weak_ptr connector)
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