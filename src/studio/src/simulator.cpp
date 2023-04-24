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

std::vector<float> lit_cube_vertices =
{
    -1.0f,  1.0f, -1.0f, 1.0f,  1.0f, -1.0f, -1.0f,  1.0f,  1.0f, 1.0f,  1.0f,  1.0f, // +Y
    -1.0f,  -1.0f, -1.0f, 1.0f,  -1.0f, -1.0f, -1.0f,  -1.0f,  1.0f, 1.0f,  -1.0f,  1.0f, // -Y
        1.0f,  1.0f,  1.0f, 1.0f,  1.0f, -1.0f, 1.0f, -1.0f,  1.0f, 1.0f, -1.0f, -1.0f, // +X
    -1.0f,  1.0f,  1.0f, -1.0f,  1.0f, -1.0f, -1.0f, -1.0f,  1.0f, -1.0f, -1.0f, -1.0f, // -X
    -1.0f,  1.0f, 1.0f, 1.0f,  1.0f, 1.0f, -1.0f, -1.0f, 1.0f, 1.0f, -1.0f, 1.0f, // +Z
    -1.0f,  1.0f, -1.0f, 1.0f,  1.0f, -1.0f, -1.0f, -1.0f, -1.0f, 1.0f, -1.0f, -1.0f // -Z
};

std::vector<unsigned int> lit_cube_indices =
{
    8, 9, 10, 9, 11, 10,
    14, 13, 12, 14, 15, 13,
    1, 2, 0, 3, 2, 1,
    4, 6, 5, 5, 6, 7,
    17, 18, 16, 19, 18, 17,
    20, 22, 21, 21, 22, 23
};

std::vector<float> lit_cube_normals =
{
    0.0f, 1.0f, 0.0f,  0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
    0.0f, -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, -1.0f, 0.0f,  0.0f, -1.0f, 0.0f, 
    1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
    -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
    0.0f, 0.0f, -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, -1.0f
};

std::vector<float> getnormals(std::vector<unsigned int> &indices, std::vector<float> &vertices)
{
    std::vector<float> normals;
    for (int i = 0; i < indices.size(); i += 3) 
    {
        glm::vec3 v1(vertices[indices[i]*3], vertices[indices[i]*3+1], vertices[indices[i]*3+2]);
        glm::vec3 v2(vertices[indices[i+1]*3], vertices[indices[i+1]*3+1], vertices[indices[i+1]*3+2]);
        glm::vec3 v3(vertices[indices[i+2]*3], vertices[indices[i+2]*3+1], vertices[indices[i+2]*3+2]);

        glm::vec3 normal = glm::normalize(glm::cross(v2 - v1, v3 - v1));

        for (int j = 0; j < 3; j++) 
        {
            normals.push_back(normal.x);
            normals.push_back(normal.y);
            normals.push_back(normal.z);
        }
    }
    return normals;
}

// Axis object
// , object{{
//           0, 0, 0,       1, -0.2f, 0,       1, 0.2f, 0,
//           0, 0, 0,   -0.2f,     2, 0,    0.2f,    2, 0,
//           0, 0, 0,   -0.2f,     0, 3,    0.2f,    0, 3,
//          },
//          {
//           0, 1, 2,
//           3, 4, 5,
//           6, 7, 8
//          },
//          {
//             0, 0, -1,   0, 0, -1,     0, 0, -1,
//             0, 0, -1,   0, 0, -1,     0, 0, -1,
//             0, 1,  0,   0, 1,  0,     0, 1,  0
//          }
//         }

Simulator::Simulator()
    : osi::Simulator()
    , myShaders{{"lit", std::make_shared<Shader>("./data/shaders/lightshader.vert",
                                                 "./data/shaders/lightshader.frag")},
                {"basic", std::make_shared<Shader>("./data/shaders/basicshader.vert",
                                                   "./data/shaders/basicshader.frag")}}
    , camera{60.0f}
    , cam_frame{{0.0f, 1.0f, 6.0f}}
    , cam_control{&cam_frame}
    , objects{std::make_shared<Object>(lit_cube_vertices, lit_cube_indices, lit_cube_normals),
              std::make_shared<Object>(lit_cube_vertices, lit_cube_indices, lit_cube_normals, glm::vec3(1.0f, 1.0f, 1.0f))}
    , obj_frames{std::make_shared<Frame>(),
                 std::make_shared<Frame>(glm::vec3(1.2f, 2.0f, 2.0f ))}
    , obj_controls{std::make_shared<ObjectController>(obj_frames[0].get()),
                   std::make_shared<ObjectController>(obj_frames[1].get())}
{
    objects[1]->setShaderType("basic");
    obj_frames[1]->setScale(glm::vec3(0.1f, 0.1f, 0.1f));
    camera.setWindowSize(window().size()); 
    obj_controls[0]->rotate(glm::vec3(0.0f, 50.0f, 0.0f));
}

Simulator::~Simulator() {}
  
void Simulator::update()
{
    // Update the state (i.e., transform objects, create/destroy objects, ... )
    
    process_input();
    process_mouse(); 
    // obj_controls[0]->rotate(glm::vec3(1.0f, 0.0f, 0.0f)); // Rotation around x-axis demo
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
    
    gfx_draw(myShaders, camera, objects, cam_frame, obj_frames, cam_control, obj_controls, grid, grid_frame);
}

// Object movement now works only for the first input object
void Simulator::process_input()
{
    if (!window().has_keyboard_focus())
        return;

    if (keyboard().down().contains("O"))
    {
        obj_controls[0]->setStep(timer().dt());
        obj_controls[0]->move(keyboard().down());
    }
    else
    {
        cam_control.setStep(timer().dt());
        cam_control.move(keyboard().down());
    }

    int fill_mode = keyboard().down().contains("X") ? GL_LINE : GL_FILL; // MTO DO: change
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

        if (!editor_running || (editor_running && window().is_resized()))
        {
            cam_control.setSens(window().pixel_size_in_meters().x,
                                window().pixel_size_in_meters().y);
            editor_running = true;
        }
        xoffset *= cam_control.getSens().x;
        yoffset *= cam_control.getSens().y;
    }

    cam_control.turn(xoffset, yoffset);
}
}
