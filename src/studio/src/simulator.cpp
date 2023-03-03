#include <studio/simulator.hpp>
#include <osi/opengl.hpp>
#include <osi/gui.hpp>
#include <gfx/temp_file.hpp>

namespace studio {

Simulator::Simulator()
    : osi::Simulator()
{}

void Simulator::update()
{
    // Update the state (i.e., transform objects, create/destroy objects, ... )
}

void Simulator::present()
{
    // Present the state to the user (i.e., render objects)

    // For now, we just clear screen buffers and show some gui widget.
    glClearColor(0.25f, 0.25f, 0.25f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    ImGui::Begin("ImGui dialog");
	    ImGui::Text("Hello, world!");
	ImGui::End();
}

}
