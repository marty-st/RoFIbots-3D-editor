#include <algo/misc.hpp>

#include <rofi/connector.hpp>
#include <rofi/voxel.hpp>

bool check_grid_alignment(node_ptr node)
{
    auto pos = node->getPositionWorld();
    auto epsilon = 0.0001f;
    return glm::all(glm::epsilonEqual(pos, glm::round(pos), epsilon));
}

node_ptr find_node_with_rofi_object(const std::vector<node_ptr> &nodes, objectbase_ptr object)
{
    using namespace rofi;
    auto voxel_to_find = std::dynamic_pointer_cast<Voxel>(object);
    auto connector_to_find = std::dynamic_pointer_cast<Connector>(object);

    for (auto &node : nodes)
    {
        const auto objects = node->getObjects();
        for (const auto &obj : objects)
        {
            if (voxel_to_find)
            {
                if (const auto voxel = std::dynamic_pointer_cast<Voxel>(obj);
                    voxel && voxel.get() == voxel_to_find.get())
                    return node;
            }
            else if (connector_to_find)
            {
                if (const auto connector = std::dynamic_pointer_cast<Connector>(obj);
                    connector && connector.get() == connector_to_find.get())
                    return node;
            }
        }

        if (auto node_from_child = find_node_with_rofi_object(node->getChildren(), object);
            node_from_child)
            return node_from_child;
    }

    return nullptr;
}

glm::quat get_connector_face_rotation(glm::vec3 local_direction)
{
    ASSUMPTION(glm::length(local_direction) == 1.0f);
    return glm::rotation(rofi::enum_to_vec(rofi::side::z_neg), local_direction);
}

glm::quat get_shared_voxel_face_rotation(glm::vec3 local_direction)
{
    ASSUMPTION(glm::length(local_direction) == 1.0f);
    return glm::rotation(rofi::enum_to_vec(rofi::side::z_neg), -local_direction);
}