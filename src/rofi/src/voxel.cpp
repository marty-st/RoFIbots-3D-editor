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
    auto locked_connector = connector.lock();
    std::vector<enum class side> to_remove;

    for (auto [key, val] : connections)
    {
        if (val.lock() == locked_connector)
            to_remove.emplace_back(key); 
    }

    ASSUMPTION(!to_remove.empty());

    for (auto key : to_remove)
        connections.erase(key);
}

void Voxel::disconnectAll()
{
    connections.clear();
}
}