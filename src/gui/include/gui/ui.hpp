#ifndef UI_INCLUDED
#define UI_INCLUDED

#include <osi/gui.hpp>
#include <studio/simulator.hpp>

#include <string.h>

//using namespace studio;
// std::string state_to_str(state &control_state);

std::string state_to_str(studio::state &control_state);
void show_ui(studio::state &control_state);

#endif
