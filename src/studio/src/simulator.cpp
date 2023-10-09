#include <studio/simulator.hpp>

#include <algo/cursor.hpp> // TEMPORARY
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
Simulator::Simulator()
    : osi::Simulator()
    , my_shaders{{"lit", std::make_shared<Shader>("./data/shaders/lightshader.vert",
                                                 "./data/shaders/lightshader.frag")},
                {"basic", std::make_shared<Shader>("./data/shaders/basicshader.vert",
                                                   "./data/shaders/basicshader.frag")}}
    , obj_controls{std::make_shared<ObjectController>()}
    , cam_controls{std::make_shared<CameraController>()}
{
    /* ROTATE FIRST OBJECT */
    obj_controls[object_ctrl_type]->setFrame(scene->getScene()[0]->getFrame());
    obj_controls[object_ctrl_type]->rotate(glm::vec3(0.0f, 50.0f, 0.0f));
    obj_controls[object_ctrl_type]->rotate(glm::vec3(45.0f, 0.0f, 0.0f));  

    /* SET ACTIVE CAMERA AND CONTROLLER TYPE 
     * ADD ACTIVE CAMERAS HERE. */
    scene->addActiveCamera(scene->getCameras()[0]);
    scene->getActiveCameras()[0].lock()->setWindowSize(window().size());
    cam_controls[active_camera_type]->setFrame(scene->getActiveCameras()[0].lock()->getFrame());
}

Simulator::~Simulator() {}
  
void Simulator::update()
{
    /* Update the state (i.e., transform objects, create/destroy objects, ... ) */
    
    // scene->findCameras(scene->getScene());
    // scene->findLights(scene->getScene());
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

void Simulator::selectObject()
{
    if (!mouse().just_released().contains("MouseLeft"))
        return;

    auto [ ray_position, ray_direction ] = getPickRay(scene, mouse(), window());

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

    auto [ ray_position, ray_direction ] = getPickRay(scene, mouse(), window());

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

    auto [ ray_position , ray_direction ] = getPickRay(scene, mouse(), window());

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
