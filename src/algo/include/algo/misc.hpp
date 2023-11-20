#ifndef MISC_INCLUDED
#define MISC_INCLUDED

#include <common/frame.hpp>
#include <utils/math.hpp>

#include <cmath>
#include <memory>

using frame_ptr = std::shared_ptr<Frame>;

bool check_grid_alignment(frame_ptr frame);

#endif