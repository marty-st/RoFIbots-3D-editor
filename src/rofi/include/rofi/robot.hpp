#ifndef ROBOT_INCLUDED
#define ROBOT_INCLUDED

#include <common/node.hpp>
#include <rofi/module.hpp>

namespace rofi
{

class Module
{
    node_ptr node;
    std::vector<Module> modules;
};

}

#endif