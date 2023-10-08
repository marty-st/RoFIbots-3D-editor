#include <studio/simulator.hpp>

#include <filein/obj_loader.hpp>
#include <gfx/render.hpp>
#include <gui/ui.hpp>
#include <osi/opengl.hpp>
#include <utils/assumptions.hpp>

#include <algorithm>
#include <iostream>
#include <limits>
#include <filesystem>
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
    // findCameras(scene);
    // findLights(scene);
    scene->findCameras(scene->getScene());
    scene->findLights(scene->getScene());

    /* ROTATE FIRST OBJECT */
    obj_controls[object_ctrl_type]->setFrame(scene->getScene()[0]->getFrame());
    obj_controls[object_ctrl_type]->rotate(glm::vec3(0.0f, 50.0f, 0.0f));
    obj_controls[object_ctrl_type]->rotate(glm::vec3(45.0f, 0.0f, 0.0f));  

    /* SET ACTIVE CAMERA AND CONTROLLER TYPE 
     * ADD ACTIVE CAMERAS HERE. */
    // active_cameras.emplace_back(cameras[0]);
    scene->addActiveCamera(scene->getCameras()[0]);
    // active_cameras[0]->setWindowSize(window().size()); 
    scene->getActiveCameras()[0].lock()->setWindowSize(window().size());
    // cam_controls[active_camera_type]->setFrame(active_cameras[0]->getFrame());
    cam_controls[active_camera_type]->setFrame(scene->getActiveCameras()[0].lock()->getFrame());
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

    show_ui(control_state);

    for (auto &active_cam : scene->getActiveCameras())
    {
        if (window().is_resized())
        {
            active_cam.lock()->setWindowSize(window().size());
        }
        gfx_draw(my_shaders, scene->getLights(), active_cam.lock(), scene->getScene());
    }
    
}

// void Simulator::findLights(const std::vector<node_ptr> &scene)
// {
//     for (auto &node : scene)
//     {
//         for (auto &object : node->getObjects())
//         {
//             auto light = dynamic_pointer_cast<Light>(object);
//             if (light)
//                 lights.emplace_back(light);
//         } 
//         findLights(node->getChildren());
//     }
// }

// void Simulator::findCameras(const std::vector<node_ptr> &scene)
// {
//     for (auto &node : scene)
//     {
//         for (auto &object : node->getObjects())
//         {
//             auto camera = dynamic_pointer_cast<Camera>(object);
//             if (camera)
//                 cameras.emplace_back(camera);
//         } 
//         findCameras(node->getChildren());
//     }
// }

void Simulator::createScene()
{
    /* ADD DEFAULT CUBE */
    Mesh cube(lit_cube_vertices, lit_cube_indices, lit_cube_normals);
    // scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(Frame{})));
    // scene.back()->addObject(std::make_shared<Mesh>(std::move(cube)));
    // auto cube_ptr = scene.back()->getObjects()[0];

    scene->addNode(Frame{});
    scene->addMesh(scene->getScene().back(), cube);

    // // AXIS OBJECT
    // Mesh axis(axis_obj_vertices, axis_obj_indices, axis_obj_normals);
    // axis.setShaderType("basic");
    // scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(Frame{glm::vec3(3, 2, 0)})));
    // scene.back()->addObject(std::make_shared<Mesh>(std::move(axis)));
    // scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(Frame{glm::vec3(5, 1, -4)})));
    // scene.back()->addObject(cube_ptr);

    scene->addNode(glm::vec3(5, 1, -4));
    scene->addMesh(scene->getScene().back(), cube);

    // TRIANGLE
    Mesh triangle(triangle_vertices, triangle_indices);
    triangle.setShaderType("basic");
    //scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(Frame{glm::vec3(-2, 1, 0)})));
    // scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(Frame{glm::vec3(0, -0.5f, 0)})));
    // scene.back()->addObject(std::make_shared<Mesh>(std::move(triangle)));

    scene->addNode(glm::vec3(0, -0.5f, 0));
    scene->addMesh(scene->getScene().back(), triangle);

    /* ADD LIGHT CUBE AND ITS LIGHT */
    // scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(Frame{glm::vec3(1.2f, 2.0f, 2.0f)})));
    // scene.back()->addObject(std::make_shared<Mesh>(lit_cube_vertices, 
    //                                                  lit_cube_indices, 
    //                                                  std::vector<float>{},
    //                                                  glm::vec3(1.0f, 1.0f, 1.0f), 
    //                                                  "basic"));
    // scene.back()->getFrame()->setScale(glm::vec3(0.1f, 0.1f, 0.1f));
    // scene.back()->addObject(std::make_shared<Light>(glm::vec3(1.0f, 1.0f, 1.0f), scene.back()->getFrame()));


    Mesh light_cube(lit_cube_vertices, 
                    lit_cube_indices, 
                    std::vector<float>{},
                    glm::vec3(1.0f, 1.0f, 1.0f), 
                    "basic");
    scene->addNode(glm::vec3(1.2f, 2.0f, 2.0f));
    scene->getScene().back()->getFrame()->setScale(glm::vec3(0.1f, 0.1f, 0.1f));
    scene->addMesh(scene->getScene().back(), light_cube);
    scene->addLight(scene->getScene().back(), glm::vec3(1.0f, 1.0f, 1.0f));

    /* ADD GRID */
    // scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(glm::vec3(0, 0, 0))));
    mesh_ptr grid = std::make_shared<Mesh>(generate_grid_vertices(100), 
                                               generate_grid_indices(100), 
                                               std::vector<float>{},
                                               glm::vec3(0.5f, 0.5f, 0.5f), 
                                               "basic");
    grid->setDrawMode(GL_LINES);     
    grid->setSelectability(false);   

    // scene.back()->addObject(std::move(grid)); 

    scene->addNode(Frame{});
    scene->addMesh(scene->getScene().back(), std::move(grid));

    /* ADD DEER */
    // scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(glm::vec3(0, 2, 0))));
    // mesh_ptr deer = load_object("./data/models/deer.obj");
    // scene.back()->getFrame()->setScale(glm::vec3(0.01f, 0.01f, 0.01f));
    // scene.back()->addObject(std::move(deer));
    scene->addMeshNode("./data/models/deer.obj", glm::vec3(0, 2, 0));
    scene->getScene().back()->getFrame()->setScale(glm::vec3(0.01f, 0.01f, 0.01f));

    /* ADD .OBJ CUBE */
    // scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(glm::vec3(-3, 2, 0))));
    // mesh_ptr file_cube = load_object("./data/models/cube.obj");
    // scene.back()->addObject(std::move(file_cube));
    scene->addMeshNode("./data/models/cube.obj", glm::vec3(-3, 2, 0));

    /* ADD .OBJ VASE */
    // scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(glm::vec3(2, 1, -1))));
    // mesh_ptr vase = load_object("./data/models/smooth_vase.obj");
    // scene.back()->addObject(std::move(vase));
    scene->addMeshNode("./data/models/smooth_vase.obj", glm::vec3(2, 1, -1));

    // /* ADD .OBJ GIRAFFE */
    // scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(glm::vec3(-5, 1, 3))));
    // mesh_ptr giraffe = load_object("./data/models/final_giraffe.obj");
    // scene.back()->addObject(std::move(giraffe));

    /* ADD CAMERA */
    // scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(glm::vec3(0.0f, 1.0f, 6.0f))));
    // scene.back()->addObject(std::make_shared<Camera>(60.0f, scene.back()->getFrame()));
    scene->addCameraNode(60.0f, glm::vec3(0.0f, 1.0f, 6.0f));
}

/* Object movement now works only for one object */
void Simulator::processInput()
{
    if (!window().has_keyboard_focus())
        return;

    if (keyboard().down().contains("O") && scene->getSelection())
    {
        for (auto &controller : obj_controls)
        {
            controller->setup(timer().dt(), scene->getSelection()->getFrame());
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

// void Simulator::addRay(glm::vec3 ray_position, glm::vec3 ray_direction)
// {
//     mesh_ptr ray = std::make_shared<Mesh>(Mesh{{0, 0, 0, ray_direction.x, ray_direction.y, ray_direction.z},
//                                                      {0, 1}, {}, glm::vec3(0.5f, 1, 0.31f), "basic"});
//     ray->setDrawMode(GL_LINES);
//     ray->setSelectability(false);

//     frame_ptr ray_frame = std::make_shared<Frame>(ray_position);
//     scene.emplace_back(std::make_shared<Node>(ray_frame));
//     scene.back()->addObject(std::move(ray));
// }

// void Simulator::addSelectionAABB(node_ptr node)
// {
//     scene.emplace_back(std::make_shared<Node>(node->getFrame()));
//     selection_AABB = scene.back();
//     for (auto &object : node->getObjects())
//     {
//         auto obj = dynamic_pointer_cast<Mesh>(object);
//         if (!obj)
//             continue;
        
//         Mesh obj_bbox(obj->getAABB().getVertices(), obj->getAABB().getIndices(), 
//                         std::vector<float>{}, glm::vec3(0.5f, 1, 0.31f), "basic");
//         obj_bbox.setSelectability(false);
//         obj_bbox.setDrawMode(GL_LINES);
//         scene.back()->addObject(std::make_shared<Mesh>(std::move(obj_bbox)));
//     }
// }

// void Simulator::addPreAddAABB(node_ptr node, Frame position)
// {
//     scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(position)));
//     pre_add_AABB = scene.back();
//     for (auto &object : node->getObjects())
//     {
//         auto obj = dynamic_pointer_cast<Mesh>(object);
//         if (!obj)
//             continue;
            
//         Mesh obj_bbox(obj->getAABB().getVertices(), obj->getAABB().getIndices(), 
//                         std::vector<float>{}, glm::vec3(0.5f, 1, 0.31f), "basic");
//         obj_bbox.setSelectability(false);
//         obj_bbox.setDrawMode(GL_LINES);
//         scene.back()->addObject(std::make_shared<Mesh>(std::move(obj_bbox)));
//     }
// }

std::pair<glm::vec3, glm::vec3> Simulator::getPickRay()
{
    camera_ptr camera = scene->getActiveCameras()[0].lock(); // Should be changed to which viewport is in focus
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

// void Simulator::removeNode(node_ptr node)
// {
//     if (!node)
//         return;
//     auto it = std::find(scene.begin(), scene.end(), node);
//     if (it != scene.end())
//         scene.erase(it);
//     node = nullptr;
// }

// void Simulator::changeDrawMode(node_ptr node, unsigned int mode)
// {
//     for (auto &object : node->getObjects())
//     {
//         auto obj = dynamic_pointer_cast<Mesh>(object);
//         if (!obj)
//             continue;
//         obj->setDrawMode(mode);
//     }
// }

// void Simulator::manageSelection(node_ptr nearest_node)
// {
//     removeNode(selection_AABB);

//     if (!nearest_node)
//     {
//         selection = nullptr;
//         return;
//     }
//     selection = nearest_node;
//     addSelectionAABB(nearest_node);
// }

void Simulator::selectObject()
{
    if (!mouse().just_released().contains("MouseLeft"))
        return;

    auto [ ray_position, ray_direction ] = getPickRay();

    auto nearest_node = find_intersection(scene->getScene(), ray_position, ray_direction);

    scene->manageSelection(nearest_node);
}

void Simulator::moveObject()
{
    if(!scene->getSelection())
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
    if (!object_moving && find_intersection(scene->getScene(), ray_position, ray_direction) != scene->getSelection()) 
        return;

    /* Controller setup */
    auto controller = obj_controls[object_ctrl_type];
    controller->setup(timer().dt(), scene->getSelection()->getFrame());

    if (keyboard().down().contains("LeftShift"))
        controller->mouseElevationMove(ray_position, ray_direction, 
                                         scene->getActiveCameras()[0].lock()->getFrame()->getRotation(), 
                                         prev_plane_intersect, object_moving);
    else
        controller->mouseHorizontalMove(ray_position, ray_direction, prev_plane_intersect, object_moving);
}

void Simulator::rotateObject()
{
    if (!scene->getSelection())
        return;
    auto controller = obj_controls[object_ctrl_type];
    controller->setup(timer().dt(), scene->getSelection()->getFrame());
    controller->mouseRotate(mouse());
}

void Simulator::addObject()
{
    if (!scene->getSelection() || !(mouse().just_released().contains("MouseLeft") || mouse().down().contains("MouseLeft")))
        return;

    glm::vec3 position = scene->getSelection()->getFrame()->getPosition();
    glm::quat rotation = scene->getSelection()->getFrame()->getRotation();
    glm::vec3 scale = scene->getSelection()->getFrame()->getScale();

    auto [ ray_position , ray_direction ] = getPickRay();

    float distance = glm::length(ray_position - position);
    
    auto new_item_pos = ray_position + distance * ray_direction;
    Frame new_item_frame(new_item_pos, rotation, scale);
    Node selection_copy(std::make_shared<Frame>(new_item_frame));

    // TO DO: rewrite ifs in this method - ugly
    if ((!scene->getPreAddAABB() && mouse().down().contains("MouseLeft"))
        || mouse().just_released().contains("MouseLeft"))
    {    
        for (auto &object : scene->getSelection()->getObjects())
            selection_copy.addObject(object);   
    }

    if (!scene->getPreAddAABB() && mouse().down().contains("MouseLeft"))
        scene->addPreAddAABB(std::make_shared<Node>(std::move(selection_copy)), new_item_frame);
    else if (mouse().down().contains("MouseLeft"))
        scene->getPreAddAABB()->setFrame(std::make_shared<Frame>(new_item_frame));
    else if (mouse().just_released().contains("MouseLeft"))
    {
        scene->addNode(std::move(selection_copy));
        scene->setSelection(scene->getScene().back());
        scene->manageSelection(scene->getSelection());

        scene->removeNode(scene->getPreAddAABB());
        scene->setPreAddAABB(nullptr);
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

node_ptr find_intersection(const std::vector<node_ptr> &scene, glm::vec3 ray_position, glm::vec3 ray_direction)
{
    node_ptr nearest_node = nullptr;
    float nearest_t = std::numeric_limits<float>::infinity();
    for (auto &node : scene)
    {
        for (auto &object : node->getObjects())
        {
            auto obj = dynamic_pointer_cast<Mesh>(object);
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
