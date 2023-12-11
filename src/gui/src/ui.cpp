#include <gui/ui.hpp>

#include <iostream>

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

void show_ui(const osi::Window &window, bool &help_displayed, edit::state &control_state, rofi::connector_type &c_type)
{
    debug_controls(control_state);
    connector_controls(window, c_type);
    show_help(window, help_displayed);

	ImGui::End();
}

void debug_controls(edit::state &control_state)
{
    using namespace edit;
    ImGui::SetNextWindowPos(ImVec2(0, 0));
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
}

void connector_controls(const osi::Window &window, rofi::connector_type &c_type)
{
	ImGui::SetNextWindowPos(ImVec2(window.size().x - 200.0f, 0.0f), ImGuiCond_Always);

    int con_type_count = 4;
    float window_height = ImGui::GetTextLineHeightWithSpacing() * static_cast<float>(con_type_count) 
                         + ImGui::GetStyle().ItemSpacing.y * static_cast<float>(con_type_count + 1)
                         + ImGui::GetTextLineHeightWithSpacing() * 3;

    ImGui::SetNextWindowSize(ImVec2(200.0f, window_height), ImGuiCond_Always);
    ImGui::Begin("Connector Options",  nullptr, ImGuiWindowFlags_NoMove 
                                                | ImGuiWindowFlags_NoResize 
                                                | ImGuiWindowFlags_NoCollapse);

    ImGui::Text("Choose a type:");

    using namespace rofi;
    if(ImGui::RadioButton("Fixed", c_type == connector_type::fixed))
        c_type = connector_type::fixed;
    if(ImGui::RadioButton("Open", c_type == connector_type::open))
        c_type = connector_type::open;
    if(ImGui::RadioButton("Rotational", c_type == connector_type::rotation))
        c_type = connector_type::rotation;
    if(ImGui::RadioButton("Shared Rotational", c_type == connector_type::shared_rotation))
        c_type = connector_type::shared_rotation;

ImGui::End();
}
void show_edit_error_msg(const osi::Window &window, const std::string &message, const double error_start_second, const double current_second)
{
    if (current_second - error_start_second > 2)
        return;

    auto message_c_str = message.c_str();

    ImGui::SetNextWindowPos(ImVec2(0, window.size().y - ImGui::GetTextLineHeight() - 50), ImGuiCond_Always);
    auto text_size = ImGui::CalcTextSize(message_c_str);
    ImGui::SetNextWindowSize(ImVec2(text_size.x + 15, text_size.y), ImGuiCond_Always);

    ImGui::Begin("Error", nullptr, ImGuiWindowFlags_NoTitleBar 
                                   | ImGuiWindowFlags_NoResize 
                                   | ImGuiWindowFlags_NoCollapse);
    ImGui::Text(message_c_str);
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
                                   window.size().y - text_size.y - 50.0f), 
                            ImGuiCond_Always);
    ImGui::Begin("Help_Minimized", nullptr, ImGuiWindowFlags_NoTitleBar 
                                   | ImGuiWindowFlags_NoResize 
                                   | ImGuiWindowFlags_NoCollapse);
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
    ImGui::BulletText("Press 'E' to add a body.");
    ImGui::BulletText("Press 'Q' to add a connector.");
    ImGui::BulletText("Press Shift + 'E' / 'Q' to remove a body / connector.");
    // Add more help information as needed

    auto button_size = ImGui::CalcTextSize("OK");
    ImGui::SetCursorPosX((ImGui::GetWindowSize().x - button_size.x) / 2.0f);
    ImGui::SetCursorPosY((ImGui::GetWindowSize().y - button_size.y - 15.0f));
    if (ImGui::Button("OK")) {
        help_displayed = false;
    }

    ImGui::End();
}