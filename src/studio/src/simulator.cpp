#include <studio/simulator.hpp>
#include <osi/opengl.hpp>
#include <osi/gui.hpp>
#include <utils/assumptions.hpp>

#include <glad/glad.h>
#include <gfx/shader.hpp>
#include <gfx/render.hpp>
#include <iostream>
#include <vector>

#include <glm/gtc/constants.hpp>
#include <limits>
#include <algorithm>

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

// Triangle
std::vector<float> triangle_vertices = { 0, -0.2f, 0.5f,  0.7f, 0.3f, 0,  -0.5f, 0.5f, 1 };
std::vector<unsigned int> triangle_indices = { 0, 1, 2 };

// Axis object
std::vector<float> axis_obj_vertices = 
        {
          0, 0, 0,       1, -0.2f, 0,       1, 0.2f, 0,
          0, 0, 0,   -0.2f,     2, 0,    0.2f,    2, 0,
          0, 0, 0,   -0.2f,     0, 3,    0.2f,    0, 3,
        };

std::vector<unsigned int> axis_obj_indices = 
        { 0, 1, 2,
          3, 4, 5,
          6, 7, 8
        };
std::vector<float> axis_obj_normals = 
          { 0, 0, -1,   0, 0, -1,     0, 0, -1,
            0, 0, -1,   0, 0, -1,     0, 0, -1,
            0, 1,  0,   0, 1,  0,     0, 1,  0
          };

Simulator::Simulator()
    : osi::Simulator()
    , myShaders{{"lit", std::make_shared<Shader>("./data/shaders/lightshader.vert",
                                                 "./data/shaders/lightshader.frag")},
                {"basic", std::make_shared<Shader>("./data/shaders/basicshader.vert",
                                                   "./data/shaders/basicshader.frag")}}
    , obj_controls{std::make_shared<ObjectController>()}
    , cam_controls{std::make_shared<CameraController>()}
{
    create_scene();
    find_cameras(scene);
    find_lights(scene);

    /* SET ACTIVE OBJECT AND ROTATE */
    active_object_idx = 0; // 1 for light
    obj_controls[object_ctrl_type]->setFrame(scene[active_object_idx]->getFrame());
    obj_controls[object_ctrl_type]->rotate(glm::vec3(0.0f, 50.0f, 0.0f));  

    /* SET ACTIVE CAMERA AND CONTROLLER TYPE 
     * ADD ACTIVE CAMERAS HERE. */
    active_cameras.emplace_back(cameras[0]);
    active_cameras[0]->setWindowSize(window().size()); 
    cam_controls[active_camera_type]->setFrame(active_cameras[0]->getFrame());
}

Simulator::~Simulator() {}
  
void Simulator::update()
{
    /* Update the state (i.e., transform objects, create/destroy objects, ... ) */
    
    // find_cameras(scene);
    // find_lights(scene);
    process_input();
    process_mouse(); 

    /* Rotation around x-axis demo */
    // obj_controls[0]->rotate(glm::vec3(1.0f, 0.0f, 0.0f));
}

void Simulator::present()
{
    /* Present the state to the user (i.e., render objects)
     * For now, we just clear screen buffers and show some gui widget. */

    showUI();

    for (auto &active_cam : active_cameras)
    {
        if (window().is_resized())
        {
            active_cam->setWindowSize(window().size());
        }
        gfx_draw(myShaders, lights, active_cam, scene);
    }
    
}

void Simulator::showUI()
{
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(ImGui::CalcTextSize("Select Move Rotate").x * 1.5f, 80));
    ImGui::Begin("Controls", nullptr, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);
	    ImGui::Text("Object Manipulation");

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
	ImGui::End();
}

void Simulator::find_lights(const std::vector<node_ptr> &scene)
{
    for (auto &node : scene)
    {
        for (auto &object : node->getObjects())
        {
            auto light = dynamic_pointer_cast<Light>(object);
            if (light)
                lights.emplace_back(light);
        } 
        find_lights(node->getChildren());
    }
}

void Simulator::find_cameras(const std::vector<node_ptr> &scene)
{
    for (auto &node : scene)
    {
        for (auto &object : node->getObjects())
        {
            auto camera = dynamic_pointer_cast<Camera>(object);
            if (camera)
                cameras.emplace_back(camera);
        } 
        find_lights(node->getChildren());
    }
}

void Simulator::create_scene()
{
    /* ADD DEFAULT CUBE */
    Object cube(lit_cube_vertices, lit_cube_indices, lit_cube_normals);
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(Frame{})));
    scene.back()->addObject(std::make_shared<Object>(std::move(cube))); // TO DO: No move constructor?
    /* ADD CUBE AABB */
    // Object cube_bbox(cube.getAABB().getVertices(), cube.getAABB().getIndices(), std::vector<float>{}, glm::vec3(0.5f, 1, 0.31f), "basic");
    // cube_bbox.setDrawMode(GL_LINES);
    // // scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(scene.back()->getFrame()->getPosition())));
    // scene.back()->addObject(std::make_shared<Object>(std::move(cube_bbox))); 

    // AXIS OBJECT
    Object axis(axis_obj_vertices, axis_obj_indices, axis_obj_normals);
    axis.setShaderType("basic");
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(Frame{glm::vec3(3, 2, 0)})));
    scene.back()->addObject(std::make_shared<Object>(std::move(axis)));
    // Object axis_bbox(axis.getAABB().getVertices(), axis.getAABB().getIndices(), std::vector<float>{}, glm::vec3(0.5f, 1, 0.31f), "basic");
    // axis_bbox.setDrawMode(GL_LINES);
    // scene.back()->addObject(std::make_shared<Object>(std::move(axis_bbox)));

    // TRIANGLE
    Object triangle(triangle_vertices, triangle_indices);
    triangle.setShaderType("basic");
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(Frame{glm::vec3(-2, 1, 0)})));
    scene.back()->addObject(std::make_shared<Object>(std::move(triangle)));
    // Object triangle_bbox(triangle.getAABB().getVertices(), triangle.getAABB().getIndices(), std::vector<float>{}, glm::vec3(0.5f, 1, 0.31f), "basic");
    // triangle_bbox.setDrawMode(GL_LINES);
    // scene.back()->addObject(std::make_shared<Object>(std::move(triangle_bbox)));

    /* ADD LIGHT CUBE AND ITS LIGHT */
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(Frame{glm::vec3(1.2f, 2.0f, 2.0f)})));
    scene.back()->addObject(std::make_shared<Object>(lit_cube_vertices, 
                                                     lit_cube_indices, 
                                                     std::vector<float>{},
                                                     glm::vec3(1.0f, 1.0f, 1.0f), 
                                                     "basic"));
    scene.back()->getFrame()->setScale(glm::vec3(0.1f, 0.1f, 0.1f));
    scene.back()->addObject(std::make_shared<Light>(glm::vec3(1.0f, 1.0f, 1.0f), scene.back()->getFrame()));

    /* ADD GRID */
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(glm::vec3(0, 0, 0))));
    object_ptr grid = std::make_shared<Object>(generate_grid_vertices(100), 
                                               generate_grid_indices(100), 
                                               std::vector<float>{},
                                               glm::vec3(0.5f, 0.5f, 0.5f), 
                                               "basic");
    grid->setDrawMode(GL_LINES);                                            
    scene.back()->addObject(std::move(grid));

    /* ADD CAMERA */
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(glm::vec3(0.0f, 1.0f, 6.0f))));
    scene.back()->addObject(std::make_shared<Camera>(60.0f, scene.back()->getFrame()));
}

/* Object movement now works only for one object */
// TO DO: send frames to controller somewhere?
void Simulator::process_input()
{
    if (!window().has_keyboard_focus())
        return;

    if (keyboard().down().contains("O") && selection)
    {
        for (auto &controller : obj_controls)
        {
            controller->setFrame(selection->getFrame());
            controller->setStep(timer().dt());
            controller->move(keyboard().down());
        }
    }
    else
    {
        cam_controls[active_camera_type]->setStep(timer().dt());
        cam_controls[active_camera_type]->move(keyboard().down());
    }

    int fill_mode = keyboard().down().contains("X") ? GL_LINE : GL_FILL; // MTO DO: put elsewhere
    glPolygonMode(GL_FRONT_AND_BACK, fill_mode);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}

void Simulator::intersect_axis(glm::vec3 rayPosition, glm::vec3 rayDirection, std::pair<glm::vec3, glm::vec3> LH, float t_small, float t_big)
{

}

std::pair<float, float> Simulator::intersect(glm::vec3 rayPosition, glm::vec3 rayDirection, std::pair<glm::vec3, glm::vec3> LH)
{
    float tx;
    float tX;
    if (rayDirection.x == 0 && LH.first.x <= rayPosition.x && rayPosition.x <= LH.second.x)
    {
        tx = -std::numeric_limits<float>::infinity();
        tX = std::numeric_limits<float>::infinity();
    }
    else
    {
        tx = glm::min((LH.first.x - rayPosition.x) / rayDirection.x, (LH.second.x - rayPosition.x) / rayDirection.x);
        tX = glm::max((LH.first.x - rayPosition.x) / rayDirection.x, (LH.second.x - rayPosition.x) / rayDirection.x);
    }

    float ty;
    float tY;
    if (rayDirection.y == 0 && LH.first.y <= rayPosition.y && rayPosition.y <= LH.second.y)
    {
        ty = -std::numeric_limits<float>::infinity();
        tY = std::numeric_limits<float>::infinity();
    }
    else
    {
        ty = glm::min((LH.first.y - rayPosition.y) / rayDirection.y, (LH.second.y - rayPosition.y) / rayDirection.y);
        tY = glm::max((LH.first.y - rayPosition.y) / rayDirection.y, (LH.second.y - rayPosition.y) / rayDirection.y);
    }

    float tz;
    float tZ;
    if (rayDirection.z == 0 && LH.first.z <= rayPosition.z && rayPosition.z <= LH.second.z)
    {
        tz = -std::numeric_limits<float>::infinity();
        tZ = std::numeric_limits<float>::infinity(); 
    }
    else
    {
        tz = glm::min((LH.first.z - rayPosition.z) / rayDirection.z, (LH.second.z - rayPosition.z) / rayDirection.z);
        tZ = glm::max((LH.first.z - rayPosition.z) / rayDirection.z, (LH.second.z - rayPosition.z) / rayDirection.z);
    }

    float t0 = glm::max(tx, glm::max(ty, tz));
    float t1 = glm::min(tX, glm::min(tY, tZ));

    return {t0, t1};
}

void Simulator::find_intersection(glm::vec3 rayPosition, glm::vec3 rayDirection)
{
    node_ptr nearest_node = nullptr;
    float nearest_t = std::numeric_limits<float>::infinity();
    for (auto &node : scene)
    {
        for (auto &object : node->getObjects())
        {
            auto obj = dynamic_pointer_cast<Object>(object);
            if (!obj)
                continue;
            
            auto LH = obj->getAABB().getLH();
            auto t = intersect(rayPosition, rayDirection, LH);
            if (t.second > t.first || t.second < 0)
                continue;
            if (t.first < 0 && t.second < nearest_t)
            {
                nearest_t = t.second;
                nearest_node = node;
            }
            else if (t.first < nearest_t)
            {
                nearest_t = t.first;
                nearest_node = node;
            }
        }
    }
    if (nearest_node)
    {
        selection = nearest_node;
        display_selection_AABB(nearest_node);
    }
    else
    {
        selection = nullptr;
        if (selection_AABB)
        {
            // Not node tree compatible
            auto it = std::find(scene.begin(), scene.end(), selection_AABB);
            if (it != scene.end())
                scene.erase(it);
            selection_AABB = nullptr;
        }
    }    
}

void Simulator::display_selection_AABB(node_ptr node)
{
    scene.emplace_back(std::make_shared<Node>(node->getFrame()));
    selection_AABB = scene.back();
    for (auto &object : node->getObjects())
    {
        auto obj = dynamic_pointer_cast<Object>(object);
        if (!obj)
            continue;
        
        std::cout << "added AABB into scene" << std::endl;
        Object obj_bbox(obj->getAABB().getVertices(), obj->getAABB().getIndices(), std::vector<float>{}, glm::vec3(0.5f, 1, 0.31f), "basic");
        obj_bbox.setDrawMode(GL_LINES);
        scene.back()->addObject(std::make_shared<Object>(std::move(obj_bbox)));
    }
}

void Simulator::add_ray(glm::vec3 rayPosition, glm::vec3 rayDirection)
{
    object_ptr ray = std::make_shared<Object>(Object{{0, 0, 0, rayDirection.x, rayDirection.y, rayDirection.z}, {0, 1}, {}, glm::vec3(0.5f, 1, 0.31f), "basic"});
    ray->setDrawMode(GL_LINES);

    frame_ptr ray_frame = std::make_shared<Frame>(rayPosition);
    scene.emplace_back(std::make_shared<Node>(ray_frame));
    scene.back()->addObject(std::move(ray));
}

void Simulator::select_object()
{
    if (!mouse().just_released().contains("MouseLeft"))
        return;

    camera_ptr camera = active_cameras[0];

    glm::mat4 view;
    view = glm::lookAt(camera->getFrame()->getPosition(), 
                       camera->getFrame()->getPosition() + -camera->getFrame()->getRotationAxisZ(), 
                       glm::vec3(0.0f, 1.0f, 0.0f));
    glm::mat4 projection;
    projection = glm::perspective(glm::radians(camera->getFOV()), 
                                  camera->getWindowSize().x / camera->getWindowSize().y, 
                                  0.1f, 
                                  100.0f);

    /* ATTEMPT 1 */
    // https://antongerdelan.net/opengl/raycasting.html
    // float x_ = mouse().pos().x - (window().size().x / 2) - 1.0f;
    // float y_ = 1.0f - mouse().pos().y - (window().size().y / 2);
    // float z_ = 1.0f;
    // glm::vec3 ray_ndc = glm::vec3(x_, y_, z_);
    // glm::vec4 ray_clip = glm::vec4(ray_ndc.x, ray_ndc.y, -1.0f, 1.0f);

    // glm::vec4 ray_eye = glm::inverse(projection) * ray_clip;
    // ray_eye.z = -1.0f;
    // ray_eye.w = 0.0f;

    // glm::vec3 ray_wor = (glm::inverse(view) * ray_eye);
    // ray_wor = glm::normalize(ray_wor);

    // /* ATTEMPT 2 */
    // // WHITEBOARD
    // float u = static_cast<float>(mouse().pos().x - (window().size().x / 2.0f));
    // float v = static_cast<float>((window().size().y - mouse().pos().y) - (window().size().y / 2.0f));
    // glm::vec2 uv = glm::normalize(glm::vec2(u, v));

    // glm::vec3 camPos = camera->getFrame()->getPosition();
    // glm::vec3 P = camPos + 0.1f * -camera->getFrame()->getRotationAxisZ() + uv.x * camera->getFrame()->getRotationAxisX() + uv.y * camera->getFrame()->getRotationAxisY();
    // glm::vec3 w = P - camPos;
    // w = glm::normalize(w);
    // w.z = 1.0f;

    // std::cout << "P point is: " << P.x << ", " << P.y << ", " << P.z << std::endl;
    // std::cout << "camPos is: " << camPos.x << ", " << camPos.y << ", " << camPos.z << std::endl;
    // std::cout << "w vector is: " << w.x << ", " << w.y << ", " << w.z << std::endl << std::endl;


    /* ATTEMPT 3 */
    // https://gamedev.stackexchange.com/questions/12360/how-do-you-determine-which-object-surface-the-users-pointing-at-with-lwjgl/12370#12370
    //get the mouse position in screenSpace coords
    float ascpectRatio = camera->getWindowSize().x / camera->getWindowSize().y;
    float screenSpaceX = ((float) mouse().pos().x / (window().size().x / 2) - 1.0f) * ascpectRatio;
    float screenSpaceY = (1.0f - (float) mouse().pos().y / (window().size().y / 2));

    float viewRatio = glm::tan((glm::pi<float>() / (180.f/camera->getFOV()) / 2.0f));  // * zoomFactor;

    screenSpaceX = screenSpaceX * viewRatio;
    screenSpaceY = screenSpaceY * viewRatio;

    //Find the far and near camera spaces
    float nearPlane = 0.1f;
    float farPlane = 100.0f;
    glm::vec4 cameraSpaceNear = glm::vec4(screenSpaceX * nearPlane, screenSpaceY * nearPlane, -nearPlane, 1);
    glm::vec4 cameraSpaceFar = glm::vec4(screenSpaceX * farPlane,  screenSpaceY * farPlane,  -farPlane, 1);

    //Unproject the 2D window into 3D to see where in 3D we're actually clicking
    glm::mat4 tmpView = glm::mat4(view);
    glm::mat4 invView = glm::inverse(tmpView);
    // Matrix4f.transform(invView, cameraSpaceNear, worldSpaceNear); ??????????????
    glm::vec4 worldSpaceNear = invView * cameraSpaceNear;
    // Matrix4f.transform(invView, cameraSpaceFar, worldSpaceFar); ???????????????
    glm::vec4 worldSpaceFar = cameraSpaceFar * worldSpaceFar;

    //calculate the ray position and direction
    glm::vec3 rayPosition = glm::vec3(worldSpaceNear.x, worldSpaceNear.y, worldSpaceNear.z);
    glm::vec3 rayDirection = -glm::vec3(worldSpaceFar.x - worldSpaceNear.x, worldSpaceFar.y - worldSpaceNear.y, worldSpaceFar.z - worldSpaceNear.z);

    rayDirection = camera->getFrame()->getRotation() * rayDirection;

    add_ray(rayPosition, rayDirection);
    rayDirection = glm::normalize(rayDirection);

    std::cout << "rayDirection vector is: " << rayDirection.x << ", " << rayDirection.y << ", " << rayDirection.z << std::endl << std::endl;

    find_intersection(rayPosition, rayDirection);
}

void Simulator::process_mouse()
{
    cam_controls[active_camera_type]->process_mouse(mouse(), window(), editor_running);
    switch(control_state)
    {
        case state::select:
            select_object();
            break;
        case state::move:
            // happens in obj controller
            break;
        case state::rotate:
            // happens in obj controller
            break;
        default:
            break;
    }
}
}
