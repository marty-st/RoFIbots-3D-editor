#ifndef ROBOT_INCLUDED
#define ROBOT_INCLUDED

#include <common/frame.hpp>
#include <rofi/module.hpp>

#include <memory>

using frame_ptr = std::shared_ptr<Frame>;

namespace rofi
{

class Module
{
    frame_ptr frame;
    std::vector<Module> modules;
};

}

#endif