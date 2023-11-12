#include <edit/editor.hpp>
#include <algo/raycast.hpp>
#include <gfx/shapes.hpp>

#include <iostream>

namespace edit
{

void Editor::initializeEnvironment(scene_ptr scene)
{
    voxel_graph->addVoxel(scene->getScene()[0]->getFrame());
    scene->getScene()[0]->addObject(voxel_graph->getVoxels()[0]);
}

void Editor::doObjectAction(scene_ptr scene, ctrlhub_ptr controls)
{
    switch (control_state)
    {
        case state::select:
            selectObject(scene, controls);
            break;
        case state::move:
            moveObject(scene, controls);
            break;
        case state::rotate:
            rotateObject(scene, controls);
            break;
        case state::plus:
            addObject(scene, controls);
            break;
        default:
            break;
    }

    if (keyboard.just_pressed().contains("Q"))
        addConnector(scene);

    if (keyboard.just_pressed().contains("E"))
        addVoxel(scene);
}

void Editor::changeOrthoCamAxes(scene_ptr scene, ctrlhub_ptr controls)
{
    if (!keyboard.just_pressed().contains("I") 
        && !keyboard.just_pressed().contains("K") 
        && !keyboard.just_pressed().contains("L") )
        return;

    // glm::vec3 cam_levels = build_level.getAll();
    glm::vec3 cam_levels = controls->getActiveCamCtrl()->getTarget();
    std::array<glm::quat, 3> rotations = { glm::angleAxis(glm::radians(-90.0f), glm::vec3(0.0f, 1.0f, 0.0f)), // L(x-depth)
                                           glm::angleAxis(glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f)), // I (y-depth) // FIX - breaks things
                                           glm::angleAxis(glm::radians(180.0f), glm::vec3(0.0f, 1.0f, 0.0f))  }; // K (z-depth)

    std::array<glm::quat, 3> grid_rotations = {glm::angleAxis(glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f)) * glm::angleAxis(glm::radians(-90.0f), glm::vec3(0.0f, 1.0f, 0.0f)), // L(x-depth)
                                                glm::quat(), // I (y-depth)
                                                glm::angleAxis(glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f))  }; // K (z-depth)
    std::uint8_t new_active = 0;

    if (keyboard.just_pressed().contains("I"))
        new_active = 1;

    if (keyboard.just_pressed().contains("K"))
        new_active = 2;

    if (keyboard.just_pressed().contains("L"))
        new_active = 0;

    // cam_levels[new_active] += new_active == 1 ? 5.0f : -5.0f; // +5 for up-down, else -5 
    // build_level.setActiveIndex(new_active);
    controls->getActiveCamCtrl()->setRotation(rotations[new_active]);
    // controls->getActiveCamCtrl()->setPos(cam_levels[0], cam_levels[1], cam_levels[2]);
    // controls->getActiveCamCtrl()->setTarget()

    // adjustGridRotation(scene, controls, grid_rotations[new_active]);

}
void Editor::changeLevel(scene_ptr scene, ctrlhub_ptr controls) // Unused & incorrect
{
    auto prev_build_level = build_level;
    if (keyboard.just_pressed().contains("P"))
        ++build_level;
        
    if (keyboard.just_pressed().contains("O"))
        --build_level;

    // adjustGridPosition(scene, controls, build_level - prev_build_level);
}

void Editor::adjustGridPosition(scene_ptr scene, ctrlhub_ptr controls, glm::vec3 position)
{
    auto prev_active_object = controls->getActiveObjCtrl()->getFrame();
    controls->bindObject(scene->getGrid()->getFrame());
    controls->getActiveObjCtrl()->translate(position);
    controls->bindObject(prev_active_object);
}

void Editor::adjustGridRotation(scene_ptr scene, ctrlhub_ptr controls, glm::quat rotation)
{
    auto prev_active_object = controls->getActiveObjCtrl()->getFrame();
    controls->bindObject(scene->getGrid()->getFrame());
    controls->getActiveObjCtrl()->setRotation(rotation);
    controls->bindObject(prev_active_object);
}

bool Editor::isVoxel(node_ptr selection) const
{
    for (auto object : selection->getObjects())
    {
        auto obj = dynamic_pointer_cast<rofi::Voxel>(object);
        if (obj)
            return true;
    }
    return false;
}
bool Editor::isConnector(node_ptr selection) const
{
    for (auto object : selection->getObjects())
    {
        auto obj = dynamic_pointer_cast<rofi::Connector>(object);
        if (obj)
            return true;
    }
    return false;
}

voxel_ptr Editor::getVoxel(node_ptr selection)
{
    for (auto object : selection->getObjects())
    {
        auto obj = dynamic_pointer_cast<rofi::Voxel>(object);
        if (obj)
            return obj;
    }
    ASSUMPTION(false);
    return nullptr;
}

connector_ptr Editor::getConnector(node_ptr selection)
{
    for (auto object : selection->getObjects())
    {
        auto obj = dynamic_pointer_cast<rofi::Connector>(object);
        if(!obj)
            continue;
        auto fcon = dynamic_pointer_cast<rofi::FixedConnector>(obj);
        if(fcon)
            return fcon;
        auto ocon = dynamic_pointer_cast<rofi::OpenConnector>(obj);
        if(ocon)
            return ocon;
        auto rcon = dynamic_pointer_cast<rofi::RotationConnector>(obj);
        if(rcon)
            return rcon;
        auto scon = dynamic_pointer_cast<rofi::SharedRotationConnector>(obj);
        if(scon)
            return scon;
    }
    ASSUMPTION(false);
    return nullptr;
}

void Editor::selectObject(scene_ptr scene, ctrlhub_ptr controls)
{
    if (!mouse.just_released().contains("MouseLeft"))
        return;

    auto [ ray_position, ray_direction ] = get_pick_ray(scene, mouse, window);

    auto [ hit_coord, nearest_node ] = find_intersection(scene->getScene(), ray_position, ray_direction);

    /* VISUAL REPRESENTATION OF RAY */
    // scene->addRay(ray_position, hit_coord);

    scene->manageSelection(nearest_node);
    scene->manageHighlight(hit_coord, nearest_node); 
}

void Editor::rotateObject(scene_ptr scene, ctrlhub_ptr controls)
{
    if (!scene->getSelection())
        return;
    auto controller = controls->getActiveObjCtrl();
    controller->setup(timer.dt(), scene->getSelection()->getFrame());
    controller->mouseRotate(mouse);
}

void Editor::moveObject(scene_ptr scene, ctrlhub_ptr controls)
{
    if(!scene->getSelection())
        return;

    // Mouse held down with init. click not on object
    if (!object_moving && !mouse.just_pressed().contains("MouseLeft")) 
        return;

    // User stopped movement
    if (object_moving && !mouse.down().contains("MouseLeft"))
    {
        object_moving = false;
        return;
    }

    auto [ ray_position, ray_direction ] = get_pick_ray(scene, mouse, window);

    // Initial click not onto the selected object
    if (!object_moving && find_intersection(scene->getScene(), ray_position, ray_direction).second != scene->getSelection()) 
        return;

    /* Controller setup */
    auto controller = controls->getActiveObjCtrl();
    controller->setup(timer.dt(), scene->getSelection()->getFrame());

    if (keyboard.down().contains("LeftShift"))
        controller->mouseElevationMove(ray_position, ray_direction, 
                                         scene->getActiveCameras()[0].lock()->getFrame()->getRotation(), 
                                         prev_plane_intersect, object_moving);
    else
        controller->mouseHorizontalMove(ray_position, ray_direction, prev_plane_intersect, object_moving);
}

void Editor::addObject(scene_ptr scene, ctrlhub_ptr controls)
{
    if (!scene->getSelection() || !(mouse.just_released().contains("MouseLeft") || mouse.down().contains("MouseLeft")))
        return;

    glm::vec3 position = scene->getSelection()->getFrame()->getPosition();
    glm::quat rotation = scene->getSelection()->getFrame()->getRotation();
    glm::vec3 scale = scene->getSelection()->getFrame()->getScale();

    auto [ ray_position , ray_direction ] = get_pick_ray(scene, mouse, window);

    bool cam_is_perspective = scene->getActiveCameras()[0].lock()->isPerspective();
    float distance = cam_is_perspective
                     ? glm::length(ray_position - position)
                     : 1.0f;
    
    auto new_item_pos = ray_position + distance * ray_direction;

    if (!cam_is_perspective)
        new_item_pos[build_level.getActiveIndex()] = build_level.getActive();

    Frame new_item_frame(new_item_pos, rotation, scale);
    Node selection_copy(std::make_shared<Frame>(new_item_frame));

    // TO DO: rewrite ifs in this method - ugly
    if ((!scene->getPreAddAABB() && mouse.down().contains("MouseLeft"))
        || mouse.just_released().contains("MouseLeft"))
    {    
        for (auto &object : scene->getSelection()->getObjects())
            selection_copy.addObject(object);   
    }

    if (!scene->getPreAddAABB() && mouse.down().contains("MouseLeft"))
        scene->addPreAddAABB(std::make_shared<Node>(std::move(selection_copy)), new_item_frame);
    else if (mouse.down().contains("MouseLeft"))
        scene->getPreAddAABB()->setFrame(std::make_shared<Frame>(new_item_frame));
    else if (mouse.just_released().contains("MouseLeft"))
    {
        scene->addNode(std::move(selection_copy));
        scene->setSelection(scene->getScene().back());
        scene->manageSelection(scene->getSelection());

        scene->removeNode(scene->getPreAddAABB());
        scene->setPreAddAABB(nullptr);
    }
}

void Editor::addConnector(scene_ptr scene)
{
    /* CHECK VALID HIGHLIGHT */
    if (!scene->getHighlight())
        return;
    if (!isVoxel(scene->getSelection()))
    {
        std::cout << "To add a connector, you must select a voxel to add it to." << std::endl;
        return;
    }

    /* CHECK IF VOXEL SIDE HAS A CONNECTOR ALREADY */
    auto voxel = getVoxel(scene->getSelection());
    if (voxel->getConnections().contains(rofi::vec_to_enum(scene->getHighlightDirection())))
    {
        std::cout << "Voxel already contains connector in this direction" << std::endl;
        return;
    }
        

    /* PUT NODE INTO SCENE */
    glm::vec3 position = scene->getSelection()->getFrame()->getPosition() + 
                         scene->getHighlightDirection() * scene->getSelection()->getFrame()->getScale();

    position = scene->getSelection()->getFrame()->getRotationMat() * glm::vec4(position, 1.0f);

    // NOTE: with rotation, the position of the next added component is rotated also
    // Frame new_item_frame(position, glm::quat(1.0f, scene->getHighlightDirection()), glm::vec3(0.1f, 0.1f, 0.1f));
    Frame new_item_frame(position,  glm::quat(1.0f, 0.0f, 0.0f, 0.0f), glm::vec3(0.1f, 0.1f, 0.1f));
    scene->addNode(new_item_frame);

    /* PUT MESH INTO SCENE */
    {
        using namespace shapes;
        Mesh connector = Mesh(lit_cube_vertices, lit_cube_indices, lit_cube_normals, glm::vec3(1.0f, 0.0f, 0.0f));
        scene->addMesh(scene->getScene().back(), connector);
    }
    /* PUT CONNECTOR INTO VOXEL_GRAPH AND JOIN WITH SELECTED VOXEL */
    {
        using namespace rofi;
        auto connector = voxel_graph->addConnector(scene->getScene().back()->getFrame(), connector_type::fixed);
        scene->getScene().back()->addObject(connector);
        voxel_graph->join(connector, scene->getHighlightDirection(), voxel);
    }

    scene->manageSelection(scene->getScene().back());
    scene->manageHighlight(glm::vec3(), nullptr);

}

void Editor::addVoxel(scene_ptr scene)
{
    /* CHECK VALID HIGHLIGHT */
    if (!scene->getHighlight())
        return;

    if (!isConnector(scene->getSelection()))
    {
        std::cout << "To add a voxel, you must select a connector to add it to." << std::endl;
        return;
    }
    
    // TO DO: This never triggers
    /* CHECK IF CONNECTOR DOESN'T ALREADY HAVE TWO CONNECTIONS */
    auto connector = getConnector(scene->getSelection());
    if (connector->isFull())
    {
        std::cout << "connector already has 2 connections" << std::endl;
        return;
    }

    /* CHECK IF NEW VOXEL IS BEING ADDED OPPOSITE OF THE OTHER ONE */
    auto other_voxel = connector->getOtherConnection().lock();
    if (!other_voxel->getConnections().contains(rofi::vec_to_enum(scene->getHighlightDirection()))
        || other_voxel->getConnections()[rofi::vec_to_enum(scene->getHighlightDirection())].lock() != connector)
    {
        std::cout << "Wrong side of the connector selected - not opposite of a voxel" << std::endl;
        return;
    }

    /* PUT NODE INTO SCENE */
    // glm::vec3 position = scene->getSelection()->getFrame()->getPosition() + 
    //                      scene->getHighlightDirection() * scene->getSelection()->getFrame()->getScale() * 2.0f;
    glm::vec3 position = other_voxel->getFrame()->getPosition() + scene->getHighlightDirection();

    // NOTE: with rotation, the position of the next added component is rotated also
    // Frame new_item_frame(position, glm::quat(1.0f, scene->getHighlightDirection()), glm::vec3(0.5f, 0.5f, 0.5f));
    Frame new_item_frame(position, glm::quat(1.0f, 0.0f, 0.0f, 0.0f), glm::vec3(0.5f, 0.5f, 0.5f));
    scene->addNode(new_item_frame);
    /* PUT MESH INTO SCENE */
    {
        using namespace shapes;
        Mesh voxel = Mesh(lit_cube_vertices, lit_cube_indices, lit_cube_normals);
        scene->addMesh(scene->getScene().back(), voxel);
    }
    /* PUT VOXEL INTO VOXEL_GRAPH AND JOIN WITH SELECTED CONNECTOR */
    {
        using namespace rofi;
        auto voxel = voxel_graph->addVoxel(scene->getScene().back()->getFrame());
        scene->getScene().back()->addObject(voxel);
        // NOTE: The tiny little '-' very important here
        voxel_graph->join(connector, -scene->getHighlightDirection(), voxel);
    }

    scene->manageSelection(scene->getScene().back());
    scene->manageHighlight(glm::vec3(), nullptr);
}

}
