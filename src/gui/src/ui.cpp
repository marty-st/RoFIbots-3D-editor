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

void show_ui(edit::state &control_state)
{
    using namespace edit;
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(ImGui::CalcTextSize("Select Move Rotate +").x * 1.5f, 80));
    ImGui::Begin("Controls", nullptr, ImGuiWindowFlags_NoMove 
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