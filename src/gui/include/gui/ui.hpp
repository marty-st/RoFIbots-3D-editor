#ifndef UI_INCLUDED
#define UI_INCLUDED

#include <osi/gui.hpp>

#include <edit/editor.hpp>
#include <osi/keyboard.hpp>
#include <osi/window.hpp>
#include <rofi/voxel_graph.hpp>
#include <rofi/connector.hpp>
#include <rofi/voxel.hpp>

#include <string.h>

/* UI Constants */ // TO DO: adjust for font size
static const float mode_toolbar_width = 275.0f;
static const float mode_toolbar_height = 40.0f;
static const float build_toolbar_width = 400.0f;
static const float build_toolbar_height = 50.0f;

std::string state_to_str(edit::state &control_state, rofi::connector_type &c_type);
void show_ui(const osi::Window &window, edit::UIData &data);
void show_edit_error_msg(const osi::Window &window, edit::UIData &data, const double current_second);

void mode_ui(const osi::Window &window, edit::UIData &data);
void mode_buttons(edit::UIData &data);
void set_mode_button_color(edit::UIData &data, edit::mode mode);
void debug_controls(edit::state &control_state);
void spectate_ui(const osi::Window &window);
void build_toolbar_ui(const osi::Window &window, edit::UIData &data);
void build_toolbar_buttons(edit::UIData &data);
void set_build_toolbar_button_colors(edit::UIData &data);
void save_file_ui(const osi::Window &window, edit::UIData &data);
void connector_controls(const osi::Window &window, edit::UIData &data);
void voxel_controls(const osi::Window &window, edit::UIData &data);
/* Choose what to connect to a connector */
void connector_options(const osi::Window &window, edit::UIData &data);
/* Choose what to connect to a voxel */
void voxel_options(const osi::Window &window, edit::UIData &data);
void rotation_settings(const osi::Window &window, edit::UIData &data);
void axis_options(const osi::Window &window, edit::UIData &data);

void show_help(const osi::Window &window, bool &help_displayed);
void show_help_minimized(const osi::Window &window);
void show_help_maximized(const osi::Window &window, bool &help_displayed);

#endif
