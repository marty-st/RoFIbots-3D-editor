#ifndef MISC_INCLUDED
#define MISC_INCLUDED

#include <common/node.hpp>
#include <common/objectbase.hpp>
#include <utils/math.hpp>

#include <cmath>

bool check_grid_alignment(node_ptr node);
node_ptr find_node_with_rofi_object(const std::vector<node_ptr> &nodes, objectbase_ptr object);

/* Returns a quat so that the connector's negative z-axis always faces away from the first connected voxel */
glm::quat get_connector_face_rotation(glm::vec3 local_direction);
/* Returns a quat that rotates a voxel's negative z-axis away from the shared connector  */
glm::quat get_shared_voxel_face_rotation(glm::vec3 local_direction);

#endif