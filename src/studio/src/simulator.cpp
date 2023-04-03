#include <studio/simulator.hpp>
#include <osi/opengl.hpp>
#include <osi/gui.hpp>
#include <utils/assumptions.hpp>

#include <glad/glad.h>
#include <gfx/shader.hpp>
#include <gfx/render.hpp>
#include <iostream>
#include <vector>

namespace studio {
std::vector<float> obj_vertices =
    {
        // positions
        //front
        0.2f, 0.2f, 0.2f,   // top right
        0.2f, -0.2f, 0.2f,   // bottom right
        -0.2f, -0.2f, 0.2f,  // bottom left
        -0.2f, 0.2f, 0.2f,  // top left
        //back
        0.2f, 0.2f, -0.2f,   // top right
        0.2f, -0.2f, -0.2f,  // bottom right
        -0.2f, -0.2f, -0.2f,  // bottom left
        -0.2f, 0.2f, -0.2f  // top left
    };

std::vector<unsigned int> obj_indices =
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
    // camera frame, object frame, camera, object
    , myShader{"./data/shaders/basicshader.vert",
               "./data/shaders/lightshader.frag"}
    , camera{60.0f}
    , object{{
              0, 0, 0,       1, -0.2f, 0,       1, 0.2f, 0,
              0, 0, 0,   -0.2f,     2, 0,    0.2f,    2, 0,
              0, 0, 0,   -0.2f,     0, 3,    0.2f,    0, 3,
             },
             {
              0, 1, 2,
              3, 4, 5,
              6, 7, 8
             },
             {
                0, 1, 1,   0, 0, -1,     0, 0, -1,
                0, 1, 1,   0, 0, -1,     0, 0, -1,
                0, 1, 1,   1, 0,  0,     1, 0,  0
             }
            }
    , cam_frame{{0.0f, 0.0f, 3.0f}, {0.0f, -90.0f, 0.0f}} // Setting camera rotation currently does nothing
    , obj_frame{{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }}
    , cam_control{cam_frame}
    , obj_control{obj_frame}
    // , object{{ 1.0f, -1.0f, 0.0f }, 
    //          {
    //             // positions
    //             //front
    //             0.2f, 0.2f, 0.2f,   // top right
    //             0.2f, -0.2f, 0.2f,   // bottom right
    //             -0.2f, -0.2f, 0.2f,  // bottom left
    //             -0.2f, 0.2f, 0.2f,  // top left
    //             //back
    //             0.2f, 0.2f, -0.2f,   // top right
    //             0.2f, -0.2f, -0.2f,  // bottom right
    //             -0.2f, -0.2f, -0.2f,  // bottom left
    //             -0.2f, 0.2f, -0.2f  // top left
    //         }, 
    //         {
    //             // front
    //             0, 1, 3, 1, 2, 3,
    //             // back
    //             4, 5, 7, 5, 6, 7,
    //             // right
    //             0, 1, 4, 1, 4, 5,
    //             // left
    //             2, 3, 7, 2, 6, 7,
    //             // top
    //             0, 3, 4, 3, 4, 7,
    //             // bottom
    //             1, 2, 5, 2, 5, 6
    //         }}
{
    camera.setWindowSize(window().size()); 
    //obj_control.rotate(glm::vec3(0.0f, 50.0f, 0.0f));
}

Simulator::~Simulator() {}
  
void Simulator::update()
{
    // Update the state (i.e., transform objects, create/destroy objects, ... )
    
    process_input();
    process_mouse(); 
    //obj_control.rotate(glm::vec3(1.0f, 0.0f, 0.0f)); // Rotation around x-axis demo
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
    
    gfx_draw(myShader, camera, object, cam_frame, obj_frame, cam_control, obj_control);
}

void Simulator::process_input()
{
    if (!window().has_keyboard_focus())
        return;

    if (keyboard().down().contains("O"))
    {
        obj_control.setStep(timer().dt());
        obj_control.move(keyboard().down());
    }
    else
    {
        cam_control.setStep(timer().dt());
        cam_control.move(keyboard().down());
    }

    int fill_mode = keyboard().down().contains("X") ? GL_FILL : GL_LINE; // TO DO: change
    glPolygonMode(GL_FRONT_AND_BACK, fill_mode);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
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

        cam_control.setSens(window().pixel_size_in_meters().x,  // TO DO: if window.is_resized()?
                       window().pixel_size_in_meters().y);
        xoffset *= cam_control.getSens().x;
        yoffset *= cam_control.getSens().y;
    }

    cam_control.turn(xoffset, yoffset);
}
}
