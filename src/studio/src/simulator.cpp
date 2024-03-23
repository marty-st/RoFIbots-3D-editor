#include <studio/simulator.hpp>

#include <gui/ui.hpp>
#include <utils/assumptions.hpp>

#include <iostream>

namespace studio {
Simulator::Simulator()
    : osi::Simulator()
    , my_shaders{{"lit", std::make_shared<Shader>("./data/shaders/lightshader.vert",
                                                 "./data/shaders/lightshader.frag", shader_type::basic),},
                {"basic", std::make_shared<Shader>("./data/shaders/basicshader.vert",
                                                   "./data/shaders/basicshader.frag", shader_type::lit)},
                {"skybox", std::make_shared<Shader>("./data/shaders/skybox.vert",
                                                   "./data/shaders/skybox.frag", shader_type::skybox)}}
{
    /* ROTATE FIRST OBJECT */
    // controls->bindObject(scene->getScene()[0]->getNode());
    // controls->rotate_obj(glm::vec3(0.0f, 50.0f, 0.0f));
    // controls->rotate_obj(glm::vec3(45.0f, 0.0f, 0.0f));

    /* SET ACTIVE CAMERA AND CONTROLLER TYPE 
     * ADD ACTIVE CAMERAS HERE. */
    scene->addActiveCamera(scene->getCameras()[0]);
    scene->getActiveCameras()[0].lock()->setWindowSize(window().size());
    controls->bindCamera(scene->getActiveCameras()[0].lock()->getNode());
    // editor->initializeEnvironment(scene);
}

Simulator::~Simulator() {}
  
void Simulator::update()
{
    /* Update the state (i.e., transform objects, create/destroy objects, ... ) */
    
    // scene->findCameras(scene->getScene());
    scene->findLights(scene->getScene());
    controls->processInput(scene, keyboard(), timer(), window());
    controls->processMouse(mouse(), window(), editor->getEditorRunning()); 

    editor->changePhase();
    editor->selectPhase(controls);
    editor->changeMode();
    editor->manageUI();
    editor->updateRoFIMesh();

    if (scene->getSkybox())
        gfx_context.skybox_texture = scene->getMesh(scene->getSkybox())->getTexture()->getID();

    // auto cam_node = scene->getActiveCameras()[0].lock()->getNode()->getPosition();
    // auto cam_front_vec = controls->getActiveCamCtrl()->getFrontVec();
    // std::cout << "Camera coords: X " << cam_node.x << " | Y " << cam_node.y << " | Z " << cam_node.z << std::endl;
    // std::cout << "Camera frontVec: X " << cam_front_vec.x << " | Y " << cam_front_vec.y << " | Z " << cam_front_vec.z << std::endl;
    
    /* Rotation around x-axis demo */
    // controls->rotate_obj(glm::vec3(1.0f, 0.0f, 0.0f));
}

void Simulator::present()
{
    /* Present the state to the user (i.e., render objects)
     * For now, we just clear screen buffers and show some gui widget. */

    show_ui(window(), editor->getUIData());
    show_edit_error_msg(window(), editor->getUIData(), timer().passed_seconds());

    for (auto &active_cam : scene->getActiveCameras())
    {
        if (window().is_resized())
        {
            active_cam.lock()->setWindowSize(window().size());
        }
        gfx_draw(my_shaders, scene->getLights(), active_cam.lock(), scene->getScene(), gfx_context);
    }
}

}
