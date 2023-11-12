#ifndef MODULE_INCLUDED
#define MODULE_INCLUDED

#include <common/frame.hpp>
#include <rofi/voxel_graph.hpp>

#include <memory>

using frame_ptr = std::shared_ptr<Frame>;

namespace rofi
{

class Module
{
    frame_ptr frame;
    VoxelGraph parts;
};

}

#endif