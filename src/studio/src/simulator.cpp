#include <studio/simulator.hpp>
#include <osi/opengl.hpp>
#include <osi/gui.hpp>
#include <gfx/temp_file.hpp>
#include <gfx/shader.h>
#include <glad/glad.h>
#include <iostream>

namespace studio {

Simulator::Simulator()
    : osi::Simulator()
{
    //create_shader_program(shaderProgram); //bool
    create_buffer(VAO, VBO, EBO); //bool
}

Simulator::~Simulator()
{
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    //glDeleteProgram(shaderProgram);
}
  
void Simulator::update()
{
    // Update the state (i.e., transform objects, create/destroy objects, ... )
}

void Simulator::present()
{
    // Present the state to the user (i.e., render objects)

    // For now, we just clear screen buffers and show some gui widget.
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    ImGui::Begin("ImGui dialog");
	    ImGui::Text("Hello, world!");
	ImGui::End();

    gfx_draw(myShader, VAO);
}

}
