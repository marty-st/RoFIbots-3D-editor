#ifndef UI_INCLUDED
#define UI_INCLUDED

#include <osi/gui.hpp>
#include <edit/editor.hpp>

#include <string.h>

std::string state_to_str(edit::state &control_state);
void show_ui(edit::state &control_state);

#endif
