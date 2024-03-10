#include <rofi/connector.hpp>

#include <rofi/voxel.hpp>

namespace rofi
{

void Connector::connectVoxel(enum class side s, voxel_weak_ptr voxel)
{
    ASSUMPTION(!isFull());

    (connection.first.expired() ? connection.first : connection.second) = voxel;

    ASSUMPTION(!connection.first.expired() || !connection.second.expired());

    (voxel_side.first == side::undefined ? voxel_side.first : voxel_side.second) = s;

    // ASSUMPTION(voxel_side.first != voxel_side.second); // Wrong
    ASSUMPTION(connection.first.lock() != connection.second.lock());

    if (voxel_side.first != side::undefined && voxel_side.second != side::undefined)
    {
        ASSUMPTION(!connection.first.expired() && !connection.second.expired());
        // ASSUMPTION(enum_to_vec(voxel_side.first) == -enum_to_vec(voxel_side.second)); // Wrong
    }  
}
void Connector::disconnectVoxel(voxel_weak_ptr voxel)
{
    ASSUMPTION(connection.first.lock() == voxel.lock() || connection.second.lock() == voxel.lock());
    
    if(connection.first.lock() == voxel.lock())
    {
        connection.first.reset();
        voxel_side.first = side::undefined;
    }
    else
    {
        connection.second.reset();
        voxel_side.second = side::undefined;
    }
}

void Connector::disconnectVoxel(side s)
{
    ASSUMPTION(voxel_side.first == s || voxel_side.second == s);

    if (voxel_side.first == s)
        disconnectVoxel(connection.first);
    else
        disconnectVoxel(connection.second);
}
voxel_weak_ptr Connector::getOppositeConnection()
{
    ASSUMPTION(!(connection.first.expired() && connection.second.expired()));
    ASSUMPTION(!(!connection.first.expired() && !connection.second.expired()));

    return !connection.first.expired() ? connection.first : connection.second;
}

/* Argument s: The side from which we are accessing the connector;
   Returns voxel with opposite 's'. */
voxel_weak_ptr Connector::getOppositeConnection(side s)
{
    ASSUMPTION(isFull());
    ASSUMPTION(voxel_side.first == s || voxel_side.second == s);

    return voxel_side.first != s ? connection.first : connection.second;
}

// const connector_type RotationConnector::getType(voxel_weak_ptr from_voxel)
// { 
//     if (isEmpty())
//         return connector_type::rotation;

//     if (from_voxel.expired())
//         return semantic_type;

//     // This expects, that host Voxel of Rotation connector is always first in pair
//     return from_voxel.lock() == connection.first.lock() ? connector_type::rotation : semantic_type;
// }

bool RotationConnector::isParentVoxel(voxel_weak_ptr voxel) const
{
    auto locked_voxel = voxel.lock();
    ASSUMPTION(locked_voxel);

    return locked_voxel == connection.first.lock();
}

enum class side vec_to_enum(glm::vec3 local_direction)
{
    using enum side;
    float epsilon = 0.000001f;

    if (glm::all(glm::epsilonEqual(local_direction, glm::vec3(1.0f, 0.0f, 0.0f), epsilon)))
        return x_pos;
    if (glm::all(glm::epsilonEqual(local_direction, glm::vec3(-1.0f, 0.0f, 0.0f), epsilon)))
        return x_neg;
    if (glm::all(glm::epsilonEqual(local_direction, glm::vec3(0.0f, 1.0f, 0.0f), epsilon)))
        return y_pos;
    if (glm::all(glm::epsilonEqual(local_direction, glm::vec3(0.0f, -1.0f, 0.0f), epsilon)))
        return y_neg;
    if (glm::all(glm::epsilonEqual(local_direction, glm::vec3(0.0f, 0.0f, 1.0f), epsilon)))
        return z_pos;
    if (glm::all(glm::epsilonEqual(local_direction, glm::vec3(0.0f, 0.0f, -1.0f), epsilon)))
        return z_neg;

    ASSUMPTION(false);
    // MSVC throws warning otherwise
    return undefined;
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