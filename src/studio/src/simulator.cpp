#include <studio/simulator.hpp>
#include <osi/opengl.hpp>
#include <osi/gui.hpp>
#include <utils/assumptions.hpp>

#include <glad/glad.h>
#include <gfx/shader.hpp>
#include <gfx/render.hpp>
#include <filein/obj_loader.hpp>
#include <gui/ui.hpp>
#include <iostream>
#include <vector>
#include <filesystem>

#include <glm/gtc/constants.hpp>
#include <glm/gtx/intersect.hpp>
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
    , my_shaders{{"lit", std::make_shared<Shader>("./data/shaders/lightshader.vert",
                                                 "./data/shaders/lightshader.frag")},
                {"basic", std::make_shared<Shader>("./data/shaders/basicshader.vert",
                                                   "./data/shaders/basicshader.frag")}}
    , obj_controls{std::make_shared<ObjectController>()}
    , cam_controls{std::make_shared<CameraController>()}
{
    createScene();
    findCameras(scene);
    findLights(scene);

    /* ROTATE FIRST OBJECT */
    obj_controls[object_ctrl_type]->setFrame(scene[0]->getFrame());
    obj_controls[object_ctrl_type]->rotate(glm::vec3(0.0f, 50.0f, 0.0f));
    obj_controls[object_ctrl_type]->rotate(glm::vec3(45.0f, 0.0f, 0.0f));  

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
    
    // findCameras(scene);
    // findLights(scene);
    processInput();
    processMouse(); 

    /* Rotation around x-axis demo */
    // obj_controls[0]->rotate(glm::vec3(1.0f, 0.0f, 0.0f));
}

void Simulator::present()
{
    /* Present the state to the user (i.e., render objects)
     * For now, we just clear screen buffers and show some gui widget. */

    // showUI();
    show_ui(control_state);

    for (auto &active_cam : active_cameras)
    {
        if (window().is_resized())
        {
            active_cam->setWindowSize(window().size());
        }
        gfx_draw(my_shaders, lights, active_cam, scene);
    }
    
}

// std::string Simulator::stateToStr()
// {
//     using enum state;
//     switch(control_state)
//     {
//         case select:
//             return "Select";
//         case move:
//             return "Move";
//         case rotate:
//             return "Rotate";
//         case plus:
//             return "+";
//         default:
//             return "Enum Error";
//     }
// }

// void Simulator::showUI()
// {
//     ImGui::SetNextWindowPos(ImVec2(0, 0));
//     ImGui::SetNextWindowSize(ImVec2(ImGui::CalcTextSize("Select Move Rotate +").x * 1.5f, 80));
//     ImGui::Begin("Controls", nullptr, ImGuiWindowFlags_NoMove 
//                                       | ImGuiWindowFlags_NoResize 
//                                       | ImGuiWindowFlags_NoCollapse);
// 	    ImGui::Text("Operation: %s", stateToStr().c_str());

//         if (ImGui::Button("Select"))
//         {
//             control_state = state::select;
//             std::cout << "mode: SELECT" << std::endl;
//         } 
//         ImGui::SameLine();
//         ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 10);

//         if (ImGui::Button("Move"))
//         {
//             control_state = state::move;
//             std::cout << "mode: MOVE" << std::endl;
//         }
//         ImGui::SameLine();
//         ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 10);

//         if (ImGui::Button("Rotate"))
//         {
//             control_state = state::rotate;
//             std::cout << "mode: ROTATE" << std::endl;
//         }

//         ImGui::SameLine();
//         ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 10);

//         if (ImGui::Button("+"))
//         {
//             control_state = state::plus;
//             std::cout << "mode: +" << std::endl;
//         }

// 	ImGui::End();
// }

void Simulator::findLights(const std::vector<node_ptr> &scene)
{
    for (auto &node : scene)
    {
        for (auto &object : node->getObjects())
        {
            auto light = dynamic_pointer_cast<Light>(object);
            if (light)
                lights.emplace_back(light);
        } 
        findLights(node->getChildren());
    }
}

void Simulator::findCameras(const std::vector<node_ptr> &scene)
{
    for (auto &node : scene)
    {
        for (auto &object : node->getObjects())
        {
            auto camera = dynamic_pointer_cast<Camera>(object);
            if (camera)
                cameras.emplace_back(camera);
        } 
        findCameras(node->getChildren());
    }
}

void Simulator::createScene()
{
    /* ADD DEFAULT CUBE */
    Object cube(lit_cube_vertices, lit_cube_indices, lit_cube_normals);
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(Frame{})));
    scene.back()->addObject(std::make_shared<Object>(std::move(cube)));
    auto cube_ptr = scene.back()->getObjects()[0];

    // // AXIS OBJECT
    // Object axis(axis_obj_vertices, axis_obj_indices, axis_obj_normals);
    // axis.setShaderType("basic");
    // scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(Frame{glm::vec3(3, 2, 0)})));
    // scene.back()->addObject(std::make_shared<Object>(std::move(axis)));
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(Frame{glm::vec3(5, 1, -4)})));
    scene.back()->addObject(cube_ptr);

    // TRIANGLE
    Object triangle(triangle_vertices, triangle_indices);
    triangle.setShaderType("basic");
    //scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(Frame{glm::vec3(-2, 1, 0)})));
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(Frame{glm::vec3(0, -0.5f, 0)})));
    scene.back()->addObject(std::make_shared<Object>(std::move(triangle)));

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
    grid->setSelectability(false);                                       
    scene.back()->addObject(std::move(grid));

    /* ADD DEER */
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(glm::vec3(0, 2, 0))));
    object_ptr deer = load_object("./data/models/deer.obj");
    scene.back()->getFrame()->setScale(glm::vec3(0.01f, 0.01f, 0.01f));
    scene.back()->addObject(std::move(deer));

    /* ADD .OBJ CUBE */
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(glm::vec3(-3, 2, 0))));
    object_ptr file_cube = load_object("./data/models/cube.obj");
    scene.back()->addObject(std::move(file_cube));

    /* ADD .OBJ VASE */
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(glm::vec3(2, 1, -1))));
    object_ptr vase = load_object("./data/models/smooth_vase.obj");
    scene.back()->addObject(std::move(vase));

    // /* ADD .OBJ GIRAFFE */
    // scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(glm::vec3(-5, 1, 3))));
    // object_ptr giraffe = load_object("./data/models/final_giraffe.obj");
    // scene.back()->addObject(std::move(giraffe));

    /* ADD CAMERA */
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(glm::vec3(0.0f, 1.0f, 6.0f))));
    scene.back()->addObject(std::make_shared<Camera>(60.0f, scene.back()->getFrame()));
}

/* Object movement now works only for one object */
void Simulator::processInput()
{
    if (!window().has_keyboard_focus())
        return;

    if (keyboard().down().contains("O") && selection)
    {
        for (auto &controller : obj_controls)
        {
            controller->setup(timer().dt(), selection->getFrame());
            controller->keyboardMove(keyboard().down());
        }
    }
    else
    {
        cam_controls[active_camera_type]->setStep(timer().dt());
        cam_controls[active_camera_type]->keyboardMove(keyboard().down());
    }

    int fill_mode = keyboard().down().contains("X") ? GL_LINE : GL_FILL; // MTO DO: put elsewhere
    glPolygonMode(GL_FRONT_AND_BACK, fill_mode);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}

void Simulator::addRay(glm::vec3 ray_position, glm::vec3 ray_direction)
{
    object_ptr ray = std::make_shared<Object>(Object{{0, 0, 0, ray_direction.x, ray_direction.y, ray_direction.z},
                                                     {0, 1}, {}, glm::vec3(0.5f, 1, 0.31f), "basic"});
    ray->setDrawMode(GL_LINES);
    ray->setSelectability(false);

    frame_ptr ray_frame = std::make_shared<Frame>(ray_position);
    scene.emplace_back(std::make_shared<Node>(ray_frame));
    scene.back()->addObject(std::move(ray));
}

void Simulator::addSelectionAABB(node_ptr node)
{
    scene.emplace_back(std::make_shared<Node>(node->getFrame()));
    selection_AABB = scene.back();
    for (auto &object : node->getObjects())
    {
        auto obj = dynamic_pointer_cast<Object>(object);
        if (!obj)
            continue;
        
        Object obj_bbox(obj->getAABB().getVertices(), obj->getAABB().getIndices(), 
                        std::vector<float>{}, glm::vec3(0.5f, 1, 0.31f), "basic");
        obj_bbox.setSelectability(false);
        obj_bbox.setDrawMode(GL_LINES);
        scene.back()->addObject(std::make_shared<Object>(std::move(obj_bbox)));
    }
}

void Simulator::addPreAddAABB(node_ptr node, Frame position)
{
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(position)));
    pre_add_AABB = scene.back();
    for (auto &object : node->getObjects())
    {
        auto obj = dynamic_pointer_cast<Object>(object);
        if (!obj)
            continue;
            
        Object obj_bbox(obj->getAABB().getVertices(), obj->getAABB().getIndices(), 
                        std::vector<float>{}, glm::vec3(0.5f, 1, 0.31f), "basic");
        obj_bbox.setSelectability(false);
        obj_bbox.setDrawMode(GL_LINES);
        scene.back()->addObject(std::make_shared<Object>(std::move(obj_bbox)));
    }
}

std::pair<glm::vec3, glm::vec3> Simulator::getPickRay()
{
    camera_ptr camera = active_cameras[0]; // Should be changed to which viewport is in focus
    glm::mat4 view = get_view_matrix(camera);
    glm::mat4 projection = get_projection_matrix(camera);
    
    // https://gamedev.stackexchange.com/questions/12360/how-do-you-determine-which-object-surface-the-users-pointing-at-with-lwjgl/12370#12370
    //get the mouse position in screenSpace coords
    float aspect_ratio = camera->getWindowSize().x / camera->getWindowSize().y;
    float screen_space_X = ((float) mouse().pos().x / (window().size().x / 2) - 1.0f) * aspect_ratio;
    float screen_space_Y = (1.0f - (float) mouse().pos().y / (window().size().y / 2));

    float view_ratio = glm::tan((glm::pi<float>() / (180.f/camera->getFOV()) / 2.0f));  // * zoomFactor;

    screen_space_X = screen_space_X * view_ratio;
    screen_space_Y = screen_space_Y * view_ratio;

    //Find the far and near camera spaces
    float near_plane = 0.1f;
    float far_plane = 100.0f;
    glm::vec4 camera_space_near = glm::vec4(screen_space_X * near_plane, screen_space_Y * near_plane, -near_plane, 1);
    glm::vec4 camera_space_far = glm::vec4(screen_space_X * far_plane,  screen_space_Y * far_plane,  -far_plane, 1);

    //Unproject the 2D window into 3D to see where in 3D we're actually clicking
    glm::mat4 inv_view = glm::inverse(view);
    // Matrix4f.transform(invView, cameraSpaceNear, world_space_near); ??????????????
    glm::vec4 world_space_near = inv_view * camera_space_near;
    // Matrix4f.transform(invView, cameraSpaceFar, world_space_far); ???????????????
    glm::vec4 world_space_far = camera_space_far * world_space_far;

    //calculate the ray position and direction
    glm::vec3 ray_position = glm::vec3(world_space_near.x, world_space_near.y, world_space_near.z);
    glm::vec3 ray_direction = -glm::vec3(world_space_far.x - world_space_near.x, 
                                        world_space_far.y - world_space_near.y, 
                                        world_space_far.z - world_space_near.z);

    ray_direction = camera->getFrame()->getRotation() * ray_direction;

    /* VISUAL REPRESENTATION OF RAY */
    // addRay(ray_position, ray_direction);

    ray_direction = glm::normalize(ray_direction);

    return {ray_position, ray_direction};
}

void Simulator::removeNode(node_ptr node)
{
    if (!node)
        return;
    auto it = std::find(scene.begin(), scene.end(), node);
    if (it != scene.end())
        scene.erase(it);
    node = nullptr;
}

void Simulator::changeDrawMode(node_ptr node, unsigned int mode)
{
    for (auto &object : node->getObjects())
    {
        auto obj = dynamic_pointer_cast<Object>(object);
        if (!obj)
            continue;
        obj->setDrawMode(mode);
    }
}

void Simulator::manageSelection(node_ptr nearest_node)
{
    removeNode(selection_AABB);

    if (!nearest_node)
    {
        selection = nullptr;
        return;
    }
    selection = nearest_node;
    addSelectionAABB(nearest_node);
}

void Simulator::selectObject()
{
    if (!mouse().just_released().contains("MouseLeft"))
        return;

    auto [ ray_position, ray_direction ] = getPickRay();

    auto nearest_node = find_intersection(scene, ray_position, ray_direction);

    manageSelection(nearest_node);
}

void Simulator::moveObject()
{
    if(!selection)
        return;

    // Mouse held down with init. click not on object
    if (!object_moving && !mouse().just_pressed().contains("MouseLeft")) 
        return;

    // User stopped movement
    if (object_moving && !mouse().down().contains("MouseLeft"))
    {
        object_moving = false;
        return;
    }

    auto [ ray_position, ray_direction ] = getPickRay();

    // Initial click not onto the selected object
    if (!object_moving && find_intersection(scene, ray_position, ray_direction) != selection) 
        return;

    /* Controller setup */
    auto controller = obj_controls[object_ctrl_type];
    controller->setup(timer().dt(), selection->getFrame());

    if (keyboard().down().contains("LeftShift"))
        controller->mouseElevationMove(ray_position, ray_direction, 
                                         active_cameras[0]->getFrame()->getRotation(), 
                                         prev_plane_intersect, object_moving);
    else
        controller->mouseHorizontalMove(ray_position, ray_direction, prev_plane_intersect, object_moving);
}

void Simulator::rotateObject()
{
    if (!selection)
        return;
    auto controller = obj_controls[object_ctrl_type];
    controller->setup(timer().dt(), selection->getFrame());
    controller->mouseRotate(mouse());
}

void Simulator::addObject()
{
    if (!selection || !(mouse().just_released().contains("MouseLeft") || mouse().down().contains("MouseLeft")))
        return;

    glm::vec3 position = selection->getFrame()->getPosition();
    glm::quat rotation = selection->getFrame()->getRotation();
    glm::vec3 scale = selection->getFrame()->getScale();

    auto [ ray_position , ray_direction ] = getPickRay();

    float distance = glm::length(ray_position - position);
    
    auto new_item_pos = ray_position + distance * ray_direction;
    Frame new_item_frame(new_item_pos, rotation, scale);
    Node selection_copy(std::make_shared<Frame>(new_item_frame));

    // TO DO: rewrite ifs in this method - ugly
    if ((!pre_add_AABB && mouse().down().contains("MouseLeft"))
        || mouse().just_released().contains("MouseLeft"))
    {    
        for (auto &object : selection->getObjects())
            selection_copy.addObject(object);   
    }

    if (!pre_add_AABB && mouse().down().contains("MouseLeft"))
        addPreAddAABB(std::make_shared<Node>(std::move(selection_copy)), new_item_frame);
    else if (mouse().down().contains("MouseLeft"))
        pre_add_AABB->setFrame(std::make_shared<Frame>(new_item_frame));
    else if (mouse().just_released().contains("MouseLeft"))
    {
        scene.emplace_back(std::make_shared<Node>(std::move(selection_copy)));
        selection = scene.back();
        manageSelection(selection);

        removeNode(pre_add_AABB);
        pre_add_AABB = nullptr;
    }
}

void Simulator::processMouse()
{
    cam_controls[active_camera_type]->processMouse(mouse(), window(), editor_running);
    switch(control_state)
    {
        case state::select:
            selectObject();
            break;
        case state::move:
            moveObject();
            break;
        case state::rotate:
            rotateObject();
            break;
        case state::plus:
            addObject();
            break;
        default:
            break;
    }
}

/* INDEPENDENT FUNCTIONS */

std::pair<float, float> intersect_axis(float ray_direction_a, float ray_position_a, 
                                                  float LH_first_a, float LH_second_a)
{
    float t_low;
    float t_high;
    if (ray_direction_a == 0 && LH_first_a <= ray_position_a && ray_position_a <= LH_second_a)
    {
        t_low = -std::numeric_limits<float>::infinity();
        t_high = std::numeric_limits<float>::infinity();
    }
    else
    {
        t_low = glm::min((LH_first_a - ray_position_a) / ray_direction_a, 
                         (LH_second_a - ray_position_a) / ray_direction_a);
        t_high = glm::max((LH_first_a - ray_position_a) / ray_direction_a,
                          (LH_second_a - ray_position_a) / ray_direction_a);
    }

    return { t_low, t_high };
}

std::pair<float, float> intersect(glm::vec3 ray_position, glm::vec3 ray_direction, 
                                             std::pair<glm::vec3, glm::vec3> LH)
{
    auto [ tx, tX ] = intersect_axis(ray_direction.x, ray_position.x, LH.first.x, LH.second.x);
    auto [ ty, tY ] = intersect_axis(ray_direction.y, ray_position.y, LH.first.y, LH.second.y);
    auto [ tz, tZ ] = intersect_axis(ray_direction.z, ray_position.z, LH.first.z, LH.second.z);

    float t0 = glm::max(tx, glm::max(ty, tz));
    float t1 = glm::min(tX, glm::min(tY, tZ));

    return {t0, t1};
}

node_ptr find_intersection(std::vector<node_ptr> scene, glm::vec3 ray_position, glm::vec3 ray_direction)
{
    node_ptr nearest_node = nullptr;
    float nearest_t = std::numeric_limits<float>::infinity();
    for (auto &node : scene)
    {
        for (auto &object : node->getObjects())
        {
            auto obj = dynamic_pointer_cast<Object>(object);
            if (!obj || !obj->isSelectable())
                continue;
            
            auto LH_world = obj->getAABB().getLHWorld(node);
            auto [ t0, t1 ] = intersect(ray_position, ray_direction, LH_world);

            if ( t1 < t0 || t1 < 0)
                continue;
            if (t0 < 0 && t1 < nearest_t)
            {
                nearest_t = t1;
                nearest_node = node;
            }
            else if (t0 < nearest_t)
            {
                nearest_t = t0;
                nearest_node = node;
            }
        }
    }

    return nearest_node;
}

/* UNUSED */
std::vector<float> get_normals(std::vector<unsigned int> &indices, std::vector<float> &vertices)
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

}
