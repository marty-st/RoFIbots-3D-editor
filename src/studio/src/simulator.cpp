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
    , myVBO{VBO{}}  // camera frame, object frame, camera, object
    , myEBO{EBO{}}
    , myShader{create_shader_program()}
{
    // get_vertices(vertices, v_size); TO DO
    // get_indices(indices, i_size); TO DO

    // TO DO: Following paragraph has to happen elsewhere
    // eg. create_buffer(myVAO, myVBO, myEBO); //bool
    myVAO.Bind();
    myVBO.Bind();
    myEBO.Bind();
    myVBO.SendData(vertices_cube, sizeof(vertices_cube));
    myEBO.SendData(indices_cube, sizeof(indices_cube));
    myVAO.LinkVBO(myVBO);
    // Either unbind all three or none, otherwise no cube
    myVAO.Unbind();
    myVBO.Unbind();
    myEBO.Unbind();

    camera.setWindowSize(window().size());    
}

Simulator::~Simulator()
{
    // TO DO: in one function
    myVAO.Delete();
    myVBO.Delete();
    myEBO.Delete();
}
  
void Simulator::update()
{
    // Update the state (i.e., transform objects, create/destroy objects, ... )
    process_input();
    process_mouse(); 
}

void Simulator::present()
{
    // Present the state to the user (i.e., render objects)
    // For now, we just clear screen buffers and show some gui widget.
    
    ImGui::Begin("ImGui dialog");
	    ImGui::Text("Hello, world!");
	ImGui::End();

    if (window().is_resized())
    {
        camera.setWindowSize(window().size());
    }
    
    gfx_draw(myShader, myVAO, camera);
}

void Simulator::process_input()
{
    if (!window().has_keyboard_focus())
        return;

    camera.setSpeed(timer().dt());

    // Issues not occuring anymore
    if (keyboard().down().contains("W"))
        camera.forward();
    if (keyboard().down().contains("S"))
        camera.backward();
    if (keyboard().down().contains("A"))
        camera.left();
    if (keyboard().down().contains("D"))
        camera.right();
    if (keyboard().down().contains("R"))
        camera.up();
    if (keyboard().down().contains("F"))
        camera.down();

    int fill_mode = keyboard().down().contains("X") ? GL_FILL : GL_LINE; // TO DO: change
    glPolygonMode(GL_FRONT_AND_BACK, fill_mode);
}

void Simulator::process_mouse()
{
    if (window().is_minimized())
        return;

    float xoffset = 0;
    float yoffset = 0;

    if (mouse().down().contains("MouseLeft")
        && window().is_mouse_in_window())
    {
        glm::i32vec2 offset = mouse().pos_delta();
        xoffset = static_cast<float>(offset.x);
        yoffset = static_cast<float>(-offset.y);

        camera.setSens(window().pixel_size_in_meters().x,  // TO DO: if window.is_resized()?
                       window().pixel_size_in_meters().y);
        xoffset *= camera.getSens().x;
        yoffset *= camera.getSens().y;
    }

    camera.turn(xoffset, yoffset);
}

}
