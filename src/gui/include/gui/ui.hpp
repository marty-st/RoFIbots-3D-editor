#ifndef UI_INCLUDED
#define UI_INCLUDED

#include <osi/gui.hpp>

#include <edit/editor.hpp>
#include <osi/keyboard.hpp>
#include <osi/window.hpp>

#include <string.h>

std::string state_to_str(edit::state &control_state, rofi::connector_type &c_type);
void show_ui(const osi::Window &window, bool &help_displayed, edit::state &control_state, rofi::connector_type &c_type);
void debug_controls(edit::state &control_state);
void connector_controls(const osi::Window &window, rofi::connector_type &c_type);

void show_edit_error_msg(const osi::Window &window, const std::string &message, const double error_start_second, const double current_second);

void show_help(const osi::Window &window, bool &help_displayed);
void show_help_minimized(const osi::Window &window);
void show_help_maximized(const osi::Window &window, bool &help_displayed);

#endif
