#ifndef MODULE_INCLUDED
#define MODULE_INCLUDED

#include <common/frame.hpp>
#include <rofi/voxel_graph.hpp>

#include <memory>

namespace rofi
{

class Module
{
    frame_ptr frame;
    VoxelGraph parts;
};

}

#endif