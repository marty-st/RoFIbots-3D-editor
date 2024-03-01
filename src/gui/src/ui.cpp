#include <gui/ui.hpp>

#include <iostream>
#include <utils/math.hpp>

std::string state_to_str(edit::state &control_state)
{
    using enum edit::state;
    switch(control_state)
    {
        case select:
            return "Select";
        case move:
            return "Move";
        case rotate:
            return "Rotate";
        case plus:
            return "+";
        default:
            return "Enum Error";
    }
}

void show_ui(const osi::Window &window, edit::UIData &data)
{
    using enum edit::mode;

    if (!data.ui_visible)
        return;

    mode_ui(window, data);

    if (data.editor_mode == build)
        // build_ui()
    {
        build_toolbar_ui(window, data);
        save_file_ui(window, data);
        // connector_controls(window, data);
        // connector_options(window, data);
            
        // voxel_controls(window, data);
        // voxel_options(window, data);

        rotation_settings(window, data);
        axis_options(window, data);
    }
    if (data.editor_mode == spectate)
        spectate_ui(window);
    
    if (data.editor_mode == debug)
        debug_controls(data.control_state);

    show_help(window, data.help);
}

void show_edit_error_msg(const osi::Window &window, edit::UIData &data, const double current_second)
{
    if (!data.vocal_error || current_second - data.error_start_second > 2)
        return;

    auto message_c_str = data.error_msg.c_str();
    auto error_name = "Invalid operation -";

    ImGui::SetNextWindowPos(ImVec2(0, window.size().y - ImGui::GetTextLineHeight() - 80), ImGuiCond_Always);
    auto text_size = ImGui::CalcTextSize(message_c_str);
    text_size.x += ImGui::CalcTextSize(error_name).x;
    ImGui::SetNextWindowSize(ImVec2(text_size.x + 30, text_size.y), ImGuiCond_Always);

    ImGui::Begin("Error", nullptr, ImGuiWindowFlags_NoDecoration);
    ImGui::Text(error_name);
    ImGui::SameLine();
    ImGui::Text(message_c_str);
    ImGui::End();
}

void mode_ui(const osi::Window &window, edit::UIData &data)
{
	ImGui::SetNextWindowPos(ImVec2(0, 0));
	ImGui::SetNextWindowSize(ImVec2(mode_toolbar_width, mode_toolbar_height));

	ImGuiWindowFlags window_flags = 0
		| ImGuiWindowFlags_NoTitleBar 
		| ImGuiWindowFlags_NoResize 
		| ImGuiWindowFlags_NoMove 
		| ImGuiWindowFlags_NoScrollbar 
		| ImGuiWindowFlags_NoSavedSettings
		;
	ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0);
	ImGui::Begin("Modes", NULL, window_flags);
	ImGui::PopStyleVar();
  
	mode_buttons(data);
  
	ImGui::End();
}

void mode_buttons(edit::UIData &data)
{
    // Use SetNextItemWidth() to set the width of a single upcoming item.
    // Use PushItemWidth()/PopItemWidth() to set the width of a group of items.
    // In real code use you'll probably want to choose width values that are proportional to your font size
    // e.g. Using '20.0f * GetFontSize()' as width instead of '200.0f', etc.

    auto button_size = ImVec2(ImGui::GetFontSize() * 5.0f, 0.0f);

    
    set_mode_button_color(data, edit::mode::build);

    if (ImGui::Button("Build", button_size)) {
        data.editor_mode = edit::mode::build;
    }
    ImGui::PopStyleColor();
    ImGui::SameLine();

    set_mode_button_color(data, edit::mode::spectate);
    
    if (ImGui::Button("Photo", button_size)) {
        data.editor_mode = edit::mode::spectate;
    }
    ImGui::PopStyleColor();
    ImGui::SameLine();

    set_mode_button_color(data, edit::mode::debug);

    if (ImGui::Button("Debug", button_size)) {
        data.editor_mode = edit::mode::debug;
    }
    ImGui::PopStyleColor();
    ImGui::SameLine();
}

void set_mode_button_color(edit::UIData &data, edit::mode mode)
{
    ImGui::PushStyleColor(ImGuiCol_Button, 
                          data.editor_mode == mode
                          ? ImVec4(0.9f, 0.41f, 0.22f, 1.0f) 
                          : ImVec4(0.1f, 0.1f, 0.1f, 1.0f));
}

void debug_controls(edit::state &control_state)
{
    using namespace edit;
    ImGui::SetNextWindowPos(ImVec2(0, mode_toolbar_height + 5.0f));
    ImGui::SetNextWindowSize(ImVec2(ImGui::CalcTextSize("Select Move Rotate +").x * 1.5f, 80));
    ImGui::Begin("Debug Controls", nullptr, ImGuiWindowFlags_NoMove 
                                      | ImGuiWindowFlags_NoResize 
                                      | ImGuiWindowFlags_NoCollapse);
	    ImGui::Text("Operation: %s", state_to_str(control_state).c_str());

        if (ImGui::Button("Select"))
        {
            control_state = state::select;
            std::cout << "mode: SELECT" << std::endl;
        } 
        ImGui::SameLine();
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 10);

        if (ImGui::Button("Move"))
        {
            control_state = state::move;
            std::cout << "mode: MOVE" << std::endl;
        }
        ImGui::SameLine();
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 10);

        if (ImGui::Button("Rotate"))
        {
            control_state = state::rotate;
            std::cout << "mode: ROTATE" << std::endl;
        }

        ImGui::SameLine();
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 10);

        if (ImGui::Button("+"))
        {
            control_state = state::plus;
            std::cout << "mode: +" << std::endl;
        }

    ImGui::End();
}

void spectate_ui(const osi::Window &window)
{
    const char* message = "Press H to toggle UI";
    auto text_size = ImGui::CalcTextSize(message);
    text_size.x += 15.0f;
    ImGui::SetNextWindowPos(ImVec2(window.size().x / 2 - text_size.x / 2, 
                                   window.size().y - text_size.y - 15.0f), 
                            ImGuiCond_Always);
    ImGui::Begin("Spectate Hint", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground);
    ImGui::Text(message);
    ImGui::End();
}

void build_toolbar_ui(const osi::Window &window, edit::UIData &data)
{
    auto window_pos_x =window.size().x * 0.5f - build_toolbar_width * 0.5f;
	ImGui::SetNextWindowPos(ImVec2(window_pos_x, window.size().y - build_toolbar_height));
	ImGui::SetNextWindowSize(ImVec2( build_toolbar_width, build_toolbar_height));

	ImGuiWindowFlags window_flags = 0
		| ImGuiWindowFlags_NoTitleBar 
		| ImGuiWindowFlags_NoResize 
		| ImGuiWindowFlags_NoMove 
		| ImGuiWindowFlags_NoScrollbar 
		| ImGuiWindowFlags_NoSavedSettings
		;
	ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0);
	ImGui::Begin("Toolbar", NULL, window_flags);
	ImGui::PopStyleVar();
  
	build_toolbar_buttons(data);
  
	ImGui::End();
}

void build_toolbar_buttons(edit::UIData &data)
{
    using namespace rofi;
    auto button_relative_offset = 20.0f;
    set_build_toolbar_button_colors(data);

    if (ImGui::Button("Voxel")) {
        data.chosen_component = component::voxel;
    }
    ImGui::SameLine();
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + button_relative_offset);
    ImGui::PopStyleColor();

    if (ImGui::Button("Fixed")) {
        data.chosen_component = component::fixed_con;
    }
    ImGui::SameLine();
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + button_relative_offset);
    ImGui::PopStyleColor();

    if (ImGui::Button("Open")) {
        data.chosen_component = component::open_con;
    }
    ImGui::SameLine();
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + button_relative_offset);
    ImGui::PopStyleColor();

    if (ImGui::Button("Rot")) {
        data.chosen_component = component::rotation_con;
    }
    ImGui::SameLine();
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + button_relative_offset);
    ImGui::PopStyleColor();

    if (ImGui::Button("Shrd Rot")) {
        data.chosen_component = component::shared_rotation_con;
    }
    ImGui::SameLine();
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + button_relative_offset);
    ImGui::PopStyleColor();
}

void set_build_toolbar_button_colors(edit::UIData &data)
{
    int component_count = 5;
    for (int i = component_count - 1; i >= 0; --i)
    {
        ImVec4 color = i == data.chosen_component ? ImVec4(0.1f, 0.3f, 0.1f, 1.0f) : ImVec4(0.4f, 0.4f, 0.4f, 1.0f);
        ImGui::PushStyleColor(ImGuiCol_Button, color);
    }
}

void save_file_ui(const osi::Window &window, edit::UIData &data)
{
    ImGui::Begin("Text Input Window");

    ImGui::Text("Enter Text:");
    
    // InputText takes a pointer to a buffer, a maximum buffer size, and optional flags
    ImGui::InputText("##ModuleNameInput", data.file_name_buffer, sizeof(data.file_name_buffer), 
                     ImGuiInputTextFlags_AutoSelectAll
                     | ImGuiInputTextFlags_AlwaysOverwrite);

    ImGui::InputInt("##ModuleIDInput", &data.module_id, 
                     ImGuiInputTextFlags_AutoSelectAll
                     | ImGuiInputTextFlags_AlwaysOverwrite
                     | ImGuiInputTextFlags_CharsDecimal);

    ImGui::InputText("##ModuleTypeInput", data.type_name_buffer, sizeof(data.type_name_buffer), 
                     ImGuiInputTextFlags_AutoSelectAll
                     | ImGuiInputTextFlags_AlwaysOverwrite);

    if (ImGui::Button("Submit")) {
        data.save_file_prompt = true;
    }

    ImGui::End();
}

void connector_controls(const osi::Window &window, edit::UIData &data)
{
    if (!data.connector_selected)
        return;
    
	auto min_width = ImGui::CalcTextSize("Connector Controls").x + 15;
    ImGui::SetNextWindowPos(ImVec2(window.size().x - min_width, 0.0f), ImGuiCond_Appearing);
    ImGui::SetNextWindowSize(ImVec2(0, 0), ImGuiCond_Appearing);
    ImGui::SetNextWindowSizeConstraints(ImVec2(min_width, 0), ImVec2(FLT_MAX, FLT_MAX));
    ImGui::Begin("Connector Controls",  nullptr, ImGuiWindowFlags_NoMove 
                                                | ImGuiWindowFlags_NoResize 
                                                | ImGuiWindowFlags_NoCollapse);

    if (ImGui::Button("Remove Connector")) {
        data.remove_connector = true;
    }

    ImGui::End();
}

void voxel_controls(const osi::Window &window, edit::UIData &data)
{
    if (!data.voxel_selected)
        return;

    auto min_width = ImGui::CalcTextSize("Voxel Controls").x + 15;
    ImGui::SetNextWindowPos(ImVec2(window.size().x - min_width, 0.0f), ImGuiCond_Appearing);
    ImGui::SetNextWindowSize(ImVec2(0, 0), ImGuiCond_Appearing);
    ImGui::SetNextWindowSizeConstraints(ImVec2(min_width, 0), ImVec2(FLT_MAX, FLT_MAX));
    ImGui::Begin("Voxel Controls",  nullptr, ImGuiWindowFlags_NoMove 
                                                | ImGuiWindowFlags_NoResize 
                                                | ImGuiWindowFlags_NoCollapse);

    if (ImGui::Button("Remove Voxel")) {
        data.remove_voxel = true;
    }

    ImGui::End();
}

void connector_options(const osi::Window &window, edit::UIData &data)
{
    if (!data.connector_selected || !data.face_highlight)
        return;

    ASSUMPTION(data.connector);

    auto prev_window_dimensions = ImGui::GetWindowSize();
    auto min_width = ImGui::CalcTextSize("Connector Options").x + 15;
    ImGui::SetNextWindowPos(ImVec2(window.size().x - min_width, prev_window_dimensions.y), ImGuiCond_Always);

    ImGui::SetNextWindowSize(ImVec2(0, 0), ImGuiCond_Appearing);
    ImGui::SetNextWindowSizeConstraints(ImVec2(min_width, 0), ImVec2(FLT_MAX, FLT_MAX));
    ImGui::Begin("Connector Options",  nullptr, ImGuiWindowFlags_NoMove 
                                                | ImGuiWindowFlags_NoResize 
                                                | ImGuiWindowFlags_NoCollapse);

    using namespace rofi;
    if (data.connector->getType(true) == connector_type::rotation)
    {
        if(ImGui::RadioButton("Fixed", data.chosen_con_type == connector_type::fixed))
            data.chosen_con_type = connector_type::fixed;
        if(ImGui::RadioButton("Open", data.chosen_con_type == connector_type::open))
            data.chosen_con_type = connector_type::open;
        if(ImGui::RadioButton("Rotational", data.chosen_con_type == connector_type::rotation))
            data.chosen_con_type = connector_type::rotation;
        if(ImGui::RadioButton("Shared Rotational", data.chosen_con_type == connector_type::shared_rotation))
            data.chosen_con_type = connector_type::shared_rotation;

        if (ImGui::Button("Set Connector")) {
            data.add_connector = true;
        }
    }
    

    if (!data.connector->isFull())
        if (ImGui::Button("Add Voxel")) {
            data.add_voxel = true;
        }

    ImGui::End();
}

void voxel_options(const osi::Window &window, edit::UIData &data)
{
    if (!data.voxel_selected || !data.face_highlight)
        return;

    ASSUMPTION(data.voxel);
    
    auto prev_window_dimensions = ImGui::GetWindowSize();
    auto min_width = ImGui::CalcTextSize("Shared Rotational").x + 45;
    ImGui::SetNextWindowPos(ImVec2(window.size().x - min_width, prev_window_dimensions.y), ImGuiCond_Always);

    ImGui::SetNextWindowSize(ImVec2(0, 0), ImGuiCond_Appearing);
    ImGui::SetNextWindowSizeConstraints(ImVec2(min_width, 0), ImVec2(FLT_MAX, FLT_MAX));
    ImGui::Begin("Voxel Options",  nullptr, ImGuiWindowFlags_NoMove 
                                                | ImGuiWindowFlags_NoResize 
                                                | ImGuiWindowFlags_NoCollapse);

    ImGui::Text("Choose a type:");

    using namespace rofi;
    if(ImGui::RadioButton("Fixed", data.chosen_con_type == connector_type::fixed))
        data.chosen_con_type = connector_type::fixed;
    if(ImGui::RadioButton("Open", data.chosen_con_type == connector_type::open))
        data.chosen_con_type = connector_type::open;
    if(ImGui::RadioButton("Rotational", data.chosen_con_type == connector_type::rotation))
        data.chosen_con_type = connector_type::rotation;
    if(ImGui::RadioButton("Shared Rotational", data.chosen_con_type == connector_type::shared_rotation))
        data.chosen_con_type = connector_type::shared_rotation;

    if (ImGui::Button("Add Connector")) {
        data.add_connector = true;
    }

    ImGui::End();
}

void rotation_settings(const osi::Window &window, edit::UIData &data)
{
    if (!data.connector_selected 
        || data.connector->getType(true) != rofi::connector_type::rotation)
        return;

    auto prev_window_dimensions = ImGui::GetWindowSize();
    auto min_width = ImGui::CalcTextSize("Rotation Limits").x * 2.0f;
    ImGui::SetNextWindowPos(ImVec2(window.size().x - min_width, prev_window_dimensions.y + 200), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(0, 0), ImGuiCond_Appearing);
    ImGui::SetNextWindowSizeConstraints(ImVec2(min_width, 0), ImVec2(FLT_MAX, FLT_MAX));

    ImGui::Begin("Rotation Limits", nullptr, ImGuiWindowFlags_NoMove 
                                                | ImGuiWindowFlags_NoResize 
                                                | ImGuiWindowFlags_NoCollapse);

    auto rot_con = std::dynamic_pointer_cast<rofi::RotationConnector>(data.connector);
    auto &neg_limit = rot_con->getNegRotationLimit();
    auto &pos_limit = rot_con->getPosRotationLimit();
    ImGui::DragFloat("Neg. Limit", &neg_limit, 0.1f, -90.0f, 90.0f);
    ImGui::DragFloat("Pos. Limit", &pos_limit, 0.1f, -90.0f, 90.0f);
    ImGui::End();

    neg_limit = glm::clamp(neg_limit, -90.0f, 90.0f);
    pos_limit = glm::clamp(pos_limit, -90.0f, 90.0f);
    if (pos_limit < neg_limit)
        pos_limit = neg_limit;
}

void axis_options(const osi::Window &window, edit::UIData &data)
{
    if (!data.voxel_selected 
        || data.chosen_con_type != rofi::connector_type::rotation)
        return;

    auto prev_window_dimensions = ImGui::GetWindowSize();
    auto min_width = ImGui::CalcTextSize("Axis Options").x * 2.0f;
    ImGui::SetNextWindowPos(ImVec2(window.size().x - min_width, prev_window_dimensions.y + 200), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(0, 0), ImGuiCond_Appearing);
    ImGui::SetNextWindowSizeConstraints(ImVec2(min_width, 0), ImVec2(FLT_MAX, FLT_MAX));

    ImGui::Begin("Axis Options", nullptr, ImGuiWindowFlags_NoMove 
                                                | ImGuiWindowFlags_NoResize 
                                                | ImGuiWindowFlags_NoCollapse);

    if(ImGui::RadioButton("Primary", data.primary_axis == true))
        data.primary_axis = true;
    if(ImGui::RadioButton("Secondary", data.primary_axis == false))
        data.primary_axis = false;

    ImGui::End();
}

void show_help(const osi::Window &window, bool &help_displayed)
{
    if (!help_displayed)
        show_help_minimized(window);
    else
        show_help_maximized(window, help_displayed);
}

void show_help_minimized(const osi::Window &window)
{
    const char* message = "Press F1 for help";
    auto text_size = ImGui::CalcTextSize(message);
    text_size.x += 15.0f;
    ImGui::SetNextWindowPos(ImVec2(window.size().x - text_size.x, 
                                   window.size().y - text_size.y - 15.0f), 
                            ImGuiCond_Always);
    ImGui::Begin("Help_Minimized", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground);
    ImGui::Text(message);
    ImGui::End();
}
void show_help_maximized(const osi::Window &window, bool &help_displayed)
{
    ImGui::SetNextWindowPos(ImVec2(window.size().x / 6.0f, window.size().y / 4.0f), ImGuiCond_Appearing);
    ImGui::SetNextWindowSize(ImVec2(window.size().x / 1.5f, window.size().y / 2.0f), ImGuiCond_Appearing);
    ImGui::Begin("Help", &help_displayed, ImGuiWindowFlags_NoCollapse);

    ImGui::Text("In the event of encountering a bug, please contact me at 525032@mail.muni.cz");
    ImGui::Separator();
    ImGui::Text("Controls:");
    ImGui::BulletText("Press 'W', 'A', 'S', 'D' to move horizontally.");
    ImGui::BulletText("Press 'R', 'F' to move vertically.");
    ImGui::BulletText("Press 'C' to center the camera to a selected object.");
    ImGui::BulletText("Press 'V' to switch between perspective and orthographic view.");
    ImGui::BulletText("Press 'I', 'K', 'L' to set camera onto a world axis.");
    ImGui::Separator();
    // ImGui::BulletText("Press 'E' to add a body.");
    // ImGui::BulletText("Press 'Q' to add a connector.");
    // ImGui::BulletText("Press Shift + 'E' / 'Q' to remove a body / connector.");
    // Add more help information as needed

    auto button_size = ImGui::CalcTextSize("OK");
    ImGui::SetCursorPosX((ImGui::GetWindowSize().x - button_size.x) / 2.0f);
    ImGui::SetCursorPosY((ImGui::GetWindowSize().y - button_size.y - 15.0f));
    if (ImGui::Button("OK")) {
        help_displayed = false;
    }

    ImGui::End();
}