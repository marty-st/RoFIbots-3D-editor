#include <edit/editor.hpp>
#include <algo/raycast.hpp>
#include <algo/misc.hpp>
#include <gfx/shapes.hpp>

#include <iostream>

namespace edit
{

void Editor::doObjectAction(ctrlhub_ptr controls)
{
    switch (control_state)
    {
        case state::select:
            selectObject(controls);
            break;
        case state::move:
            moveObject(controls);
            break;
        case state::rotate:
            rotateObject(controls);
            break;
        case state::plus:
            addObject(controls);
            break;
        default:
            break;
    }

    if (keyboard.just_pressed().contains("Q"))
        addConnector();

    if (keyboard.just_pressed().contains("E"))
        addVoxel();

    if (keyboard.just_pressed().contains("T"))
        switchRotationAxis(scene->getSelection());

    if (keyboard.down().contains("LeftShift") && keyboard.just_pressed().contains("Q"))
        removeConnector();

    if (keyboard.down().contains("LeftShift") && keyboard.just_pressed().contains("E"))
        removeVoxel();

    if (keyboard.down().contains("LeftShift") && keyboard.just_pressed().contains("P"))
        std::cout << "Breakpoint\n";
}

void Editor::changeOrthoCamAxes(ctrlhub_ptr controls)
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

    std::array<glm::quat, 3> grid_rotations = {glm::angleAxis(glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f)) 
                                               * glm::angleAxis(glm::radians(-90.0f), glm::vec3(0.0f, 1.0f, 0.0f)), // L(x-depth)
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

    // adjustGridRotation(controls, grid_rotations[new_active]);

}
void Editor::changeLevel(ctrlhub_ptr controls) // Unused & incorrect
{
    auto prev_build_level = build_level;
    if (keyboard.just_pressed().contains("P"))
        ++build_level;
        
    if (keyboard.just_pressed().contains("O"))
        --build_level;

    // adjustGridPosition(controls, build_level - prev_build_level);
}

void Editor::adjustGridPosition(ctrlhub_ptr controls, glm::vec3 position)
{
    auto prev_active_object = controls->getActiveObjCtrl()->getFrame();
    controls->bindObject(scene->getGrid()->getFrame());
    controls->getActiveObjCtrl()->translate(position);
    controls->bindObject(prev_active_object);
}

void Editor::adjustGridRotation(ctrlhub_ptr controls, glm::quat rotation)
{
    auto prev_active_object = controls->getActiveObjCtrl()->getFrame();
    controls->bindObject(scene->getGrid()->getFrame());
    controls->getActiveObjCtrl()->setRotation(rotation);
    controls->bindObject(prev_active_object);
}

bool Editor::isVoxel(node_ptr selection) const
{
    if (!selection)
        return false;
        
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
    if (!selection)
        return false;
    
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

glm::vec3 Editor::generateAxisDirection()
{
    ASSUMPTION(scene->getHighlight());

    auto highlight_direction = glm::abs(scene->getHighlightDirection());
    glm::vec3 axis_direction = glm::vec3();
    if (highlight_direction == glm::vec3(1.0f, 0.0f, 0.0f))
        axis_direction = glm::vec3(0.0f, 0.0f, 1.0f);
    if (highlight_direction == glm::vec3(0.0f, 1.0f, 0.0f))
        axis_direction = glm::vec3(1.0f, 0.0f, 0.0f);
    if (highlight_direction == glm::vec3(0.0f, 0.0f, 1.0f))
        axis_direction = glm::vec3(1.0f, 0.0f, 0.0f);

    ASSUMPTION(axis_direction != glm::vec3());

    return axis_direction;
}

void Editor::switchRotationAxis(node_ptr selection)
{
    if (!selection || !isConnector(selection) || ! scene->getHighlight())
        return;

    auto con = getConnector(selection);

    if (con->getVoxelSide().first != rofi::vec_to_enum(scene->getHighlightDirection())
        && con->getVoxelSide().second != rofi::vec_to_enum(scene->getHighlightDirection()))
        return;
    
    auto rot_con = std::dynamic_pointer_cast<rofi::RotationConnector>(con);
    if (!rot_con)
        return;

    auto new_axis_direction = glm::cross(scene->getHighlightDirection(), rot_con->getRotationAxis());
    rot_con->setRotationAxis(new_axis_direction);

    // showAxis();
}

void Editor::showAxis()
{
    if (!scene->getSelection() || !isConnector(scene->getSelection()))
    {
        scene->manageAxis(glm::vec3(), nullptr);
        return;
    }
    auto rot_con = std::dynamic_pointer_cast<rofi::RotationConnector>(getConnector(scene->getSelection()));
    if (!rot_con)
    {
        scene->manageAxis(glm::vec3(), nullptr);
        return;
    }

    scene->manageAxis(rot_con->getRotationAxis(), scene->getSelection());
}

void Editor::selectObject(ctrlhub_ptr controls)
{
    if (!mouse.just_released().contains("MouseLeft"))
        return;

    auto [ ray_position, ray_direction ] = get_pick_ray(scene, mouse, window);

    auto [ hit_coord, nearest_node ] = find_intersection(scene->getScene(), ray_position, ray_direction);

    /* VISUAL REPRESENTATION OF RAY */
    // scene->addRay(ray_position, hit_coord);

    scene->manageSelection(nearest_node);
    scene->manageHighlight(hit_coord, nearest_node);
    // showAxis();
}

void Editor::rotateObject(ctrlhub_ptr controls)
{
    if (!scene->getSelection())
        return;
    auto controller = controls->getActiveObjCtrl();
    controller->setup(timer.dt(), scene->getSelection()->getFrame());
    controller->mouseRotate(mouse);
}

void Editor::moveObject(ctrlhub_ptr controls)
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

void Editor::addObject(ctrlhub_ptr controls)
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

/* ------------ */
/* ROFI OBJECTS */
/* ------------ */

void Editor::addConnector()
{
    if (!checkConnectorRequest())
        return;

    auto new_item_frame = createConnectorFrame();
    auto node = scene->addNode(new_item_frame);

    addConnectorMesh(node);
    auto connector = createConnector(node);

    auto highlight_direction = scene->getHighlightDirection();

    auto voxel = getVoxel(scene->getSelection());
    voxel_graph->join(connector, highlight_direction, voxel);

    if (chosen_con_type == rofi::connector_type::shared_rotation)
    {
        /* auto snd_voxel = */addVoxelAtPosition(voxel->getFrame()->getPosition() + highlight_direction);
    }

    voxel_graph->joinImplicit();

    scene->manageSelection(node);
    scene->manageHighlight(glm::vec3(), nullptr);
}

bool Editor::checkConnectorRequest()
{
    if (!scene->getHighlight())
        return false;

    if (!isVoxel(scene->getSelection()))
    {
        std::cout << "To add a connector, you must select a voxel to add it to." << std::endl;
        return false;
    }

    auto selection = scene->getSelection();
    auto highlight_direction = scene->getHighlightDirection();

    auto voxel = getVoxel(selection);
    if (voxel->isConnectedAt(highlight_direction))
    {
        std::cout << "Voxel already contains connector in this direction" << std::endl;
        return false;
    }

    if (!voxel->slotCompatible(highlight_direction, chosen_con_type))
    {
        std::cout << "Voxel slot not compatible with this connector type" << std::endl;
        return false;
    }

    if (chosen_con_type == rofi::connector_type::shared_rotation
        && !voxel_graph->cellAvailable(voxel->getFrame()->getPosition() + highlight_direction)
        && !voxel_graph->getVoxelAtPosition(voxel->getFrame()->getPosition() + highlight_direction)->slotCompatible(-highlight_direction, chosen_con_type))
    {
        std::cout << "Neigbouring voxel is not compatible with a Shared Connector" << std::endl;
        return false;
    }

    return true;
}

frame_ptr Editor::createConnectorFrame()
{
    glm::vec3 position = scene->getSelection()->getFrame()->getPosition() + 
                         scene->getHighlightDirection() * (scene->getSelection()->getFrame()->getScale() / 2.0f);

    position = scene->getSelection()->getFrame()->getRotationMat() * glm::vec4(position, 1.0f);

    // TO DO: add rotations!
    Frame frame(position,  glm::quat(1.0f, 0.0f, 0.0f, 0.0f));
    return std::make_shared<Frame>(frame);
}

void Editor::addConnectorMesh(node_ptr node)
{
    using namespace shapes;
    Mesh connector = Mesh(connector_cube_vertices, lit_cube_indices, lit_cube_normals);

    using enum rofi::connector_type;
    switch(chosen_con_type)
    {
        case fixed:
            connector.setColor(glm::vec3(1.0f, 0.0f, 0.0f));
            break;
        case open:
            connector.setColor(glm::vec3(0.0f, 0.0f, 1.0f));
            break;
        case rotation:
            connector.setColor(glm::vec3(1.0f, 1.0f, 1.0f));
            break;
        case shared_rotation:
            connector.setColor(glm::vec3(0.0f, 0.0f, 0.0f));
            break;
    }
    
    scene->addMesh(node, connector);
}

connector_ptr Editor::createConnector(node_ptr node)
{
    using namespace rofi;
    using enum connector_type;
    connector_ptr connector;

    switch(chosen_con_type)
    {
        case fixed:
        case open:
            connector = voxel_graph->addConnector(node->getFrame(), chosen_con_type);
            break;
        case rotation:
            connector = voxel_graph->addConnector(node->getFrame(), chosen_con_type, generateAxisDirection(), true);
            // showAxis();
            break;
        case shared_rotation:
            connector = voxel_graph->addConnector(node->getFrame(), chosen_con_type, scene->getHighlightDirection());
            break;
    }

    node->addObject(connector);

    return connector;
}

void Editor::addVoxel()
{
    /* INITIAL VOXEL CASE */
    if (voxel_graph->getVoxels().empty() && voxel_graph->getConnections().empty())
    {
        addVoxelAtPosition(glm::vec3(0.0f, 0.0f, 0.0f));
        return;
    }
        
    if(!checkVoxelRequest())
        return;
    
    auto connector = getConnector(scene->getSelection());

    auto highlight_direction = scene->getHighlightDirection();  

    auto new_item_frame = createVoxelFrame(connector);
    if (connector->isEmpty() & !check_grid_alignment(new_item_frame))
    {
        std::cout << "Cannot add voxel there - not grid aligned." << std::endl;
        return;
    }
    auto node = scene->addNode(new_item_frame);

    addVoxelMesh(node);

    auto voxel = createVoxel(node);
    // NOTE: The tiny little '-' very important here
    voxel_graph->join(connector, -highlight_direction, voxel);
    voxel_graph->joinImplicit();

    scene->manageSelection(node);
    scene->manageHighlight(glm::vec3(), nullptr);
}

node_ptr Editor::addVoxelAtPosition(frame_ptr frame)
{
    if (!voxel_graph->cellAvailable(frame))
    {
        std::cout << "Cell occupied" << std::endl;
        return nullptr;
    }

    auto node = scene->addNode(frame);
    addVoxelMesh(node);
    createVoxel(node);

    scene->manageSelection(node);
    scene->manageHighlight(glm::vec3(), nullptr);
    voxel_graph->joinImplicit();

    return node;
}
node_ptr Editor::addVoxelAtPosition(glm::vec3 position)
{
    return addVoxelAtPosition(std::make_shared<Frame>(position));
}

bool Editor::checkVoxelRequest()
{
    /* CHECK VALID HIGHLIGHT */
    if (!scene->getHighlight())
        return false;

    if (!isConnector(scene->getSelection()))
    {
        std::cout << "To add a voxel, you must select a connector to add it to." << std::endl;
        return false;
    }

    auto connector = getConnector(scene->getSelection());
    if (connector->isFull())
    {
        std::cout << "connector already has 2 connections" << std::endl;
        return false;
    }

     /* CHECK IF NEW VOXEL IS BEING ADDED OPPOSITE OF THE OTHER ONE */
    auto highlight_direction = scene->getHighlightDirection();
    if (!connector->isEmpty())
    {
        auto other_voxel = connector->getOtherConnection().lock();
        if (!other_voxel->isConnectedAt(highlight_direction)
            || other_voxel->getConnectorAt(highlight_direction).lock() != connector)
        {
            std::cout << "Wrong side of the connector selected - not opposite of a voxel" << std::endl;
            return false;
        }
    }

    if (connector->getType() == rofi::connector_type::empty)
    {
        std::cout << "Cannot connect Voxel to an empty connector" << std::endl;
        return false;
    }

    return true;
}

frame_ptr Editor::createVoxelFrame(connector_ptr connector)
{
    // TO DO: add rotations!
    glm::vec3 position = connector->getFrame()->getPosition() + scene->getHighlightDirection() / 2.0f;
    Frame frame(position, glm::quat(1.0f, 0.0f, 0.0f, 0.0f));
    return std::make_shared<Frame>(frame);
}

void Editor::addVoxelMesh(node_ptr node)
{
    using namespace shapes;
    Mesh voxel = Mesh(voxel_cube_vertices, lit_cube_indices, lit_cube_normals);
    scene->addMesh(node, voxel);
}

voxel_ptr Editor::createVoxel(node_ptr node)
{
    using namespace rofi;
    auto voxel = voxel_graph->addVoxel(node->getFrame());
    node->addObject(voxel);
    
    return voxel;
}

void Editor::removeConnector()
{
    auto selection = scene->getSelection();
    if (!isConnector(selection))
    {
        std::cout << "Select a connector to remove" << std::endl;
        return;
    }

    /* REMOVE CONNECTOR FROM VOXEL_GRAPH */
    auto connector = getConnector(selection);
    voxel_graph->disjoinAll(connector);
    voxel_graph->removeConnector(connector);

    scene->removeNode(selection);
    scene->manageSelection(nullptr);
    scene->manageHighlight(glm::vec3(), nullptr);
}

void Editor::removeVoxel()
{
    auto selection = scene->getSelection();
    if (!isVoxel(selection))
    {
        std::cout << "Select a voxel to remove" << std::endl;
        return;
    }

    /* REMOVE VOXEL FROM VOXEL_GRAPH */
    auto voxel = getVoxel(selection);
    voxel_graph->disjoinAll(voxel);
    voxel_graph->removeVoxel(voxel);

    scene->removeNode(selection);
    scene->manageSelection(nullptr);
    scene->manageHighlight(glm::vec3(), nullptr);

    seekAndDestroyOrphans();
}

void Editor::seekOrphans(std::vector<node_ptr> &to_remove_nodes, 
                         std::vector<connector_ptr> &to_remove_connectors)
{
    for (auto node : scene->getScene())
    {
        for (auto object : node->getObjects())
        {
            auto con = std::dynamic_pointer_cast<rofi::Connector>(object);
            if (con && con->isStranded())                
            {
                to_remove_nodes.emplace_back(node);
                to_remove_connectors.emplace_back(con);
            }
        }
    }
}

void Editor::destroyOrphans(const std::vector<node_ptr> &to_remove_nodes, 
                            const std::vector<connector_ptr> &to_remove_connectors)
{
    for (auto node : to_remove_nodes)
        scene->removeNode(node);

    for (auto con : to_remove_connectors)
    {
        voxel_graph->disjoinAll(con);
        voxel_graph->removeConnector(con);
    }
        
}

void Editor::seekAndDestroyOrphans()
{
    std::vector<node_ptr> to_remove_nodes;
    std::vector<connector_ptr> to_remove_connectors;

    seekOrphans(to_remove_nodes, to_remove_connectors);
    // MTO DO: saveChildren() if nodes would have children worth saving
    destroyOrphans(to_remove_nodes, to_remove_connectors);
}

}
