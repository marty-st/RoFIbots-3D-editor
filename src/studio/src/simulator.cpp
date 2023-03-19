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
    // get_vertices(vertices, v_size);
    // get_indices(indices, i_size);
    
    myVBO.SendData(vertices_cube, sizeof(vertices_cube));
    myEBO.SendData(indices_cube, sizeof(indices_cube));
    create_buffer(myVAO, myVBO, myEBO); //bool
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

    gfx_draw(myShader, myVAO, camera);
}

void Simulator::process_input()
{
    SDL_PumpEvents();
    keyboard = SDL_GetKeyboardState(NULL);

    const float cameraSpeed = 0.05f; // adjust accordingly
    if (keyboard[SDL_SCANCODE_W])
        camera.forward();
    if (keyboard[SDL_SCANCODE_S])
        camera.backward();
    if (keyboard[SDL_SCANCODE_A])
        camera.left();
    if (keyboard[SDL_SCANCODE_D])
        camera.right();
    if (keyboard[SDL_SCANCODE_R])
        camera.up();
    if (keyboard[SDL_SCANCODE_F])
        camera.down();

    int fill_mode = keyboard[SDL_SCANCODE_X] ? GL_FILL : GL_LINE;
    glPolygonMode(GL_FRONT_AND_BACK, fill_mode);
}

void Simulator::process_mouse()
{
    //SDL_SetWindowGrab(window, SDL_TRUE); -- currently possible in run.cpp
    SDL_PumpEvents();
    SDL_Event event;
    SDL_PollEvent(&event);

    int curr_mouse_x;
    int curr_mouse_y;

    unsigned int mouse = SDL_GetMouseState(&curr_mouse_x, &curr_mouse_y);

    if (!(mouse & SDL_BUTTON_LMASK))
    {
        prev_mouse_x = curr_mouse_x;
        prev_mouse_y = curr_mouse_y;
        return;
    }

    float xoffset = static_cast<float>(curr_mouse_x - prev_mouse_x);
    float yoffset = static_cast<float>(prev_mouse_y - curr_mouse_y);

    prev_mouse_x = curr_mouse_x;
    prev_mouse_y = curr_mouse_y;

    const float sensitivity = 0.1f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    camera.setYaw(xoffset);
    camera.setPitch(yoffset);
    camera.setFrontVec();
}

}
