#ifndef MODULE_INCLUDED
#define MODULE_INCLUDED

#include <common/node.hpp>
#include <rofi/voxel_graph.hpp>

#include <memory>

namespace rofi
{

class Module
{
    node_ptr node;
    VoxelGraph parts;
};

}

#endif