#include <studio/simulator.hpp>
#include <osi/opengl.hpp>
#include <osi/gui.hpp>

#include <glad/glad.h>
#include <gfx/shader.hpp>
#include <gfx/render.hpp>
#include <iostream>

namespace studio {

float vertices_cube[] =
    {
        // positions
        //front
        0.2f, 0.2f, 0.0f,   // top right
        0.2f, -0.2f, 0.0f,   // bottom right
        -0.2f, -0.2f, 0.0f,  // bottom left
        -0.2f, 0.2f, 0.0f,  // top left
        //back
        0.2f, 0.2f, -0.4f,   // top right
        0.2f, -0.2f, -0.4f,  // bottom right
        -0.2f, -0.2f, -0.4f,  // bottom left
        -0.2f, 0.2f, -0.4f  // top left
    };

    unsigned int indices_cube[] =
    {
       // front
       0, 1, 3, 1, 2, 3,
       // back
       4, 5, 7, 5, 6, 7,
       // right
       0, 1, 4, 1, 4, 5,
       // left
       2, 3, 7, 2, 6, 7,
       // top
       0, 3, 4, 3, 4, 7,
       // bottom
       1, 2, 5, 2, 5, 6
    };

Simulator::Simulator()
    : osi::Simulator()
    , myVAO{VAO{}}
    , myVBO{VBO{}}
    , myEBO{EBO{}}
    , myShader{create_shader_program()}
{
    // unsigned int v_size;
    // unsigned int i_size;
    // float* vertices;
    // unsigned int* indices;
    // get_vertices(vertices, v_size);
    // get_indices(indices, i_size);
    
    //myVAO.Bind();
    // myVBO = VBO{vertices_cube, sizeof(vertices_cube)};
    // myEBO = EBO{indices_cube, sizeof(indices_cube)};
    myVBO.SendData(vertices_cube, sizeof(vertices_cube));
    myEBO.SendData(indices_cube, sizeof(indices_cube));
    myVAO.LinkVBO(myVBO);
    myVAO.Unbind(); // CUBE WOULD NOT SPAWN WITHOUT THIS WHYYY
    myVBO.Unbind();
    myEBO.Unbind();
    
    //create_buffer(myVAO, myVBO, myEBO); //bool
}

Simulator::~Simulator()
{
    myVAO.Delete();
    myVBO.Delete();
    myEBO.Delete();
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

    gfx_draw(myShader, myVAO);
}

}
