#include <studio/simulator.hpp>
#include <osi/opengl.hpp>
#include <osi/gui.hpp>

#include <glad/glad.h>
#include <gfx/shader.hpp>
#include <gfx/render.hpp>
#include <iostream>

namespace studio {

Simulator::Simulator()
    : osi::Simulator()
    , VBO{0}
    , VAO{0}
    , EBO{0}
    , myShader{create_shader_program()}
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
    
    ImGui::Begin("ImGui dialog");
	    ImGui::Text("Hello, world!");
	ImGui::End();

    gfx_draw(myShader, VAO);
}

}
