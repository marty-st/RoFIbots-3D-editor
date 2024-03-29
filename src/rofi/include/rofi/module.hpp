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

using module_ptr = std::shared_ptr<rofi::Module>;

#endif