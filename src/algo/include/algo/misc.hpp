#ifndef MISC_INCLUDED
#define MISC_INCLUDED

#include <common/frame.hpp>
#include <utils/math.hpp>

#include <cmath>
#include <memory>

using frame_ptr = std::shared_ptr<Frame>;

bool check_grid_alignment(frame_ptr frame)
{
    auto pos = frame->getPosition();
    return floorf(pos.x) == pos.x 
           && floorf(pos.y) == pos.y
           && floorf(pos.z) == pos.z;
}

#endif