#include <rofi/connector.hpp>

namespace rofi
{

void Connector::addVoxel(voxel_weak_ptr voxel)
{
    ASSUMPTION(connection.first.expired() || connection.second.expired());

    (!connection.first.expired() ? connection.first : connection.second) = voxel;
}
void Connector::removeVoxel(voxel_weak_ptr voxel)
{
    ASSUMPTION(connection.first.lock() == voxel.lock() || connection.second.lock() == voxel.lock());
    
    (connection.first.lock() == voxel.lock() ? connection.first.reset() : connection.second.reset());
}

voxel_weak_ptr Connector::getOtherConnection()
{
    ASSUMPTION(!(connection.first.expired() && connection.second.expired()));
    ASSUMPTION(!(!connection.first.expired() && !connection.second.expired()));

    return !connection.first.expired() ? connection.first : connection.second;
}
side vec_to_enum(glm::vec3 local_direction)
{
    using enum side;
    if (local_direction == glm::vec3(1.0f, 0.0f, 0.0f))
        return x_pos;
    if (local_direction == glm::vec3(-1.0f, 0.0f, 0.0f))
        return x_neg;
    if (local_direction == glm::vec3(0.0f, 1.0f, 0.0f))
        return y_pos;
    if (local_direction == glm::vec3(0.0f, -1.0f, 0.0f))
        return y_neg;
    if (local_direction == glm::vec3(0.0f, 0.0f, 1.0f))
        return z_pos;
    if (local_direction == glm::vec3(0.0f, 0.0f, -1.0f))
        return z_neg;

    ASSUMPTION(false);
    // MSVC throws warning otherwise
    return x_pos;
}

glm::vec3 enum_to_vec(side s)
{
    using enum side;
    switch(s)
    {
        case x_pos:
            return glm::vec3(1.0f, 0.0f, 0.0f);
        case x_neg:
            return glm::vec3(-1.0f, 0.0f, 0.0f);
        case y_pos:
            return glm::vec3(0.0f, 1.0f, 0.0f);
        case y_neg:
            return glm::vec3(0.0f, -1.0f, 0.0f);
        case z_pos:
            return glm::vec3(0.0f, 0.0f, 1.0f);
        case z_neg:
            return glm::vec3(0.0f, 0.0f, -1.0f);
        default:
            ASSUMPTION(false);
            // MSVC throws warning otherwise
            return glm::vec3();
    }
}

}