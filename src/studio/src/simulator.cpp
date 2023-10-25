#include <studio/simulator.hpp>

#include <gfx/render.hpp>
#include <gui/ui.hpp>
#include <utils/assumptions.hpp>

#include <iostream>

namespace studio {
Simulator::Simulator()
    : osi::Simulator()
    , my_shaders{{"lit", std::make_shared<Shader>("./data/shaders/lightshader.vert",
                                                 "./data/shaders/lightshader.frag")},
                {"basic", std::make_shared<Shader>("./data/shaders/basicshader.vert",
                                                   "./data/shaders/basicshader.frag")}}
{
    /* ROTATE FIRST OBJECT */
    // controls->bindObject(scene->getScene()[0]->getFrame());
    // controls->rotate_obj(glm::vec3(0.0f, 50.0f, 0.0f));
    // controls->rotate_obj(glm::vec3(45.0f, 0.0f, 0.0f));

    /* SET ACTIVE CAMERA AND CONTROLLER TYPE 
     * ADD ACTIVE CAMERAS HERE. */
    scene->addActiveCamera(scene->getCameras()[0]);
    scene->getActiveCameras()[0].lock()->setWindowSize(window().size());
    controls->bindCamera(scene->getActiveCameras()[0].lock()->getFrame());
}

Simulator::~Simulator() {}
  
void Simulator::update()
{
    /* Update the state (i.e., transform objects, create/destroy objects, ... ) */
    
    // scene->findCameras(scene->getScene());
    // scene->findLights(scene->getScene());
    controls->processInput(scene, keyboard(), timer(), window());
    controls->processMouse(mouse(), window(), editor->getEditorRunning()); 

    editor->doObjectAction(scene, controls);
    editor->changeOrthoCamAxes(scene, controls);
    // editor->changeLevel(scene, controls);

    // auto cam_frame = scene->getActiveCameras()[0].lock()->getFrame()->getPosition();
    // auto cam_front_vec = controls->getActiveCamCtrl()->getFrontVec();
    // std::cout << "Camera coords: X " << cam_frame.x << " | Y " << cam_frame.y << " | Z " << cam_frame.z << std::endl;
    // std::cout << "Camera frontVec: X " << cam_front_vec.x << " | Y " << cam_front_vec.y << " | Z " << cam_front_vec.z << std::endl;
    auto m_pressed = mouse().just_pressed();
    if (!m_pressed.empty())
    {
        std::cout << "pressed: ";
        for (auto button : m_pressed)
            std::cout << button << ", ";
        std::cout << std::endl << "held: ";
    }
    auto m_held = mouse().down();
    if (!m_held.empty())
    {
        for (auto button : m_held)
        std::cout << button << ", ";
        std::cout << std::endl;
    }
    
    /* Rotation around x-axis demo */
    // controls->rotate_obj(glm::vec3(1.0f, 0.0f, 0.0f));
}

void Simulator::present()
{
    /* Present the state to the user (i.e., render objects)
     * For now, we just clear screen buffers and show some gui widget. */

    show_ui(editor->getControlState());

    for (auto &active_cam : scene->getActiveCameras())
    {
        if (window().is_resized())
        {
            active_cam.lock()->setWindowSize(window().size());
        }
        gfx_draw(my_shaders, scene->getLights(), active_cam.lock(), scene->getScene(), editor->getLevel());
    }
    
}

}
