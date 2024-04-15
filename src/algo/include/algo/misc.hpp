#ifndef MISC_INCLUDED
#define MISC_INCLUDED

#include <common/node.hpp>
#include <common/objectbase.hpp>
#include <utils/math.hpp>

#include <cmath>

bool check_grid_alignment(node_ptr node);
node_ptr find_node_with_rofi_object(const std::vector<node_ptr> &nodes, objectbase_ptr object);

#endif