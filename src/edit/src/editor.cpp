#include <edit/editor.hpp>
#include <algo/raycast.hpp>
#include <algo/misc.hpp>
#include <gfx/shapes.hpp>

#include <iostream>

namespace edit
{

void Editor::setError(std::string message)
{
    error_msg = message;
    error_start_second = timer.passed_seconds();
}

void Editor::manageUI()
{
    if (keyboard.just_pressed().contains("F1"))
        ui.help = !ui.help;

    ui.face_highlight = scene->getHighlight() != nullptr;

    if (connector_selected)
        ui.connector = getConnector(scene->getSelection());
    else
        ui.connector = nullptr;
    if (voxel_selected)
        ui.voxel = getVoxel(scene->getSelection());
    else 
        ui.voxel = nullptr;

    if (ui.remove_connector)
    {
        removeConnector();
        ui.remove_connector = false;
    }
    if (ui.remove_voxel)
    {
        removeVoxel();
        ui.remove_voxel = false;
    }
    if (ui.add_connector)
    {
        addConnector();
        ui.add_connector = false;
    }
    if (ui.add_voxel)
    {
        addVoxel();
        ui.add_voxel = false;
    }  
}

void Editor::doObjectAction(ctrlhub_ptr controls) 
{
    /* EDIT */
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

    /* ROFI */
    connector_selected = isConnector(scene->getSelection());
    voxel_selected = isVoxel(scene->getSelection());

    manageUI();

    if (keyboard.down().contains("LeftShift") && keyboard.just_pressed().contains("Q"))
        removeConnector();
    else if (keyboard.down().contains("LeftShift") && keyboard.just_pressed().contains("E"))
        removeVoxel();
    else if (keyboard.down().contains("LeftShift") && keyboard.just_pressed().contains("P"))
        std::cout << "Breakpoint\n";
    else if (keyboard.just_pressed().contains("Q"))
        addConnector();
    else if (keyboard.just_pressed().contains("E"))
        addVoxel();

    int fill_mode = keyboard.down().contains("X") ? GL_LINE : GL_FILL; // TO DO: put elsewhere
    glPolygonMode(GL_FRONT_AND_BACK, fill_mode);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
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
    auto highlight = scene->getHighlightDirection();
    std::cout << "local " << glm::to_string(highlight) << std::endl;
    if (nearest_node)
    {
        glm::vec3 world_direction = nearest_node->getFrame()->getRotationMatWorld() * glm::vec4(highlight, 1.0f);
        std::cout << "world " << glm::to_string(world_direction) << std::endl;
    }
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
                                         scene->getActiveCameras()[0].lock()->getFrame()->getRotationWorld(), 
                                         prev_plane_intersect, object_moving);
    else
        controller->mouseHorizontalMove(ray_position, ray_direction, prev_plane_intersect, object_moving);
}

void Editor::addObject(ctrlhub_ptr controls)
{
    if (!scene->getSelection() || !(mouse.just_released().contains("MouseLeft") || mouse.down().contains("MouseLeft")))
        return;

    glm::vec3 position = scene->getSelection()->getFrame()->getPositionWorld();
    glm::quat rotation = scene->getSelection()->getFrame()->getRotationWorld();
    glm::vec3 scale = scene->getSelection()->getFrame()->getScaleWorld();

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

voxel_ptr Editor::getVoxel(node_ptr selection) const
{
    for (auto object : selection->getObjects())
    {
        auto vox_obj = std::dynamic_pointer_cast<rofi::Voxel>(object);
        if (vox_obj)
            return vox_obj;

        auto con_obj = std::dynamic_pointer_cast<rofi::Connector>(object);
        if (con_obj && con_obj->getType(true) == rofi::connector_type::rotation)
            return con_obj->getOppositeConnection().lock();
    }
    ASSUMPTION(false);
    return nullptr;
}

connector_ptr Editor::getConnector(node_ptr selection) const
{
    for (auto &object : selection->getObjects())
    {
        auto con_obj = dynamic_pointer_cast<rofi::Connector>(object);
        if(con_obj)
            return con_obj;
        if (!scene->getHighlight())
            continue;
        auto vox_obj = dynamic_pointer_cast<rofi::Voxel>(object);
        if (!vox_obj)
            continue;

        ASSUMPTION(vox_obj->isConnectedAt(scene->getHighlightDirection()));
        return vox_obj->getConnectorAt(scene->getHighlightDirection()).lock();
    }
    ASSUMPTION(false);
    return nullptr;
}

glm::vec3 Editor::getNewItemLocalDirection() const
{
    auto selection = scene->getSelection();
    ASSUMPTION(selection);
    ASSUMPTION(isConnector(selection) || isVoxel(selection));

    return isConnector(selection) && (getConnector(selection)->getType(true) == rofi::connector_type::rotation) 
           ? rofi::enum_to_vec(getConnector(selection)->getVoxelSide().first) 
           : scene->getHighlightDirection();
}

glm::vec3 Editor::generateAxisDirection()
{
    ASSUMPTION(scene->getHighlight());

    auto local_direction = glm::abs(scene->getHighlightDirection());
    glm::vec3 axis_direction = glm::vec3();
    if (local_direction == glm::vec3(1.0f, 0.0f, 0.0f))
        axis_direction = primary_axis ? glm::vec3(0.0f, 0.0f, 1.0f) : glm::vec3(0.0f, 1.0f, 0.0f);
    if (local_direction == glm::vec3(0.0f, 1.0f, 0.0f))
        axis_direction = primary_axis ? glm::vec3(1.0f, 0.0f, 0.0f) : glm::vec3(0.0f, 0.0f, 1.0f);
    if (local_direction == glm::vec3(0.0f, 0.0f, 1.0f))
        axis_direction = primary_axis ? glm::vec3(1.0f, 0.0f, 0.0f) : glm::vec3(0.0f, 1.0f, 0.0f);

    ASSUMPTION(axis_direction != glm::vec3());

    return axis_direction;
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

void Editor::addConnector()
{
    if (!checkConnectorRequest())
        return;

    auto selection = scene->getSelection();
    auto local_direction = getNewItemLocalDirection();

    if (isConnector(selection) 
        || (isVoxel(selection)
            && getVoxel(selection)->isConnectedAt(local_direction) 
            && getConnector(selection)->getType(true) == rofi::connector_type::rotation))
    {
        modifyRotationConnector(getConnector(selection));
        return;
    }

    auto new_item_frame = createConnectorFrame();

    auto connector = createConnector(new_item_frame);
    auto node = createConnectorNode(connector);
    addConnectorMesh(node);

    auto voxel = getVoxel(selection);
    voxel_graph->join(connector, local_direction, voxel);

    // TO DO: this should happen in voxel_graph
    if (chosen_con_type == rofi::connector_type::fixed || chosen_con_type == rofi::connector_type::shared_rotation)
    {
        glm::vec3 world_direction = voxel->getFrame()->getRotationMatWorld() * glm::vec4(local_direction, 1.0f);
        auto snd_voxel = addVoxelAtPosition(voxel->getFrame()->getPositionWorld() + world_direction);
        snd_voxel->getFrame()->setRotationQuat(connector->getFrame()->getRotationWorld());
    }

    voxel_graph->joinImplicit();

    scene->manageSelection(chosen_con_type == rofi::connector_type::rotation ? selection : node);
    scene->manageHighlight(glm::vec3(), nullptr);
}

bool Editor::checkConnectorRequest()
{
    if (!scene->getHighlight())
        return false;

    auto selection = scene->getSelection();
    ASSUMPTION(selection);

    if ((!isVoxel(selection) && !isConnector(selection))
        || (isConnector(selection) && getConnector(selection)->getType(true) != rofi::connector_type::rotation))
    {
        setError("To add a connector, you must select a voxel or a rotation connector");
        return false;
    }

    if (isConnector(selection) && getConnector(selection)->isFull())
    {
        setError("Connector already full, cannot change its type");
        return false;
    }

    auto local_direction = getNewItemLocalDirection();
    auto voxel = getVoxel(selection);

    if (voxel->isConnectedAt(local_direction) 
        && voxel->getConnectorAt(local_direction).lock()->getType(false) != rofi::connector_type::empty)
    {
        setError("Voxel already contains non-empty connector in this direction");
        return false;
    }

    if (!voxel->slotCompatible(local_direction, chosen_con_type))
    {
        setError("Voxel slot not compatible with this connector type");
        return false;
    }

    glm::vec3 world_direction = voxel->getFrame()->getRotationMatWorld() * glm::vec4(local_direction, 1.0f);
    if ((chosen_con_type == rofi::connector_type::shared_rotation || chosen_con_type == rofi::connector_type::fixed)
        && !voxel_graph->cellAvailable(voxel->getFrame()->getPositionWorld() + world_direction)
        && !voxel_graph->getVoxelAtPosition(voxel->getFrame()->getPositionWorld() + world_direction)->slotCompatible(-local_direction, chosen_con_type))
    {
        setError("Neigbouring voxel is not compatible with Selected Connector");
        return false;
    }

    if (chosen_con_type == rofi::connector_type::rotation)
    {
        auto axis_direction = generateAxisDirection();
        auto under_rotation = glm::cross(scene->getHighlightDirection(), axis_direction);

        if (voxel->isConnectedAt(rofi::vec_to_enum(axis_direction)) 
            || voxel->isConnectedAt(rofi::vec_to_enum(-axis_direction))
            || voxel->isConnectedAt(rofi::vec_to_enum(under_rotation))
            || voxel->isConnectedAt(rofi::vec_to_enum(-under_rotation)))
            {
                setError("Cannot hook Rotation Connector to Voxel, sides are occupied");
                return false;
            }
    }

    return true;
}

frame_ptr Editor::createConnectorFrame()
{
    /* Local (in Voxel space) position */
    auto position = getNewItemLocalDirection() * 0.5f;
    /*Rotate */
    position = scene->getSelection()->getFrame()->getRotationMatWorld() * glm::vec4(position, 1.0f);
    /* Translate */
    position += scene->getSelection()->getFrame()->getPositionWorld();

    auto rotation = scene->getSelection()->getFrame()->getRotationWorld();
    Frame frame(position,  rotation);

    return std::make_shared<Frame>(frame);
}

void Editor::addConnectorMesh(node_ptr node)
{
    using namespace shapes;
    Mesh connector = Mesh(connector_cube_vertices, lit_cube_normals, lit_cube_indices);
    // scene->addMesh(node, "./data/models/connector.obj");
    // auto connector = scene->getMesh(node);
    // node->getFrame()->setScale(glm::vec3(0.01f, 0.01f, 0.01f));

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
            node->getFrame()->setScale(glm::vec3(1.5f, 0.5f, 1.5f));
            break;
        case shared_rotation:
            connector.setColor(glm::vec3(0.0f, 0.0f, 0.0f));
            break;
    }
    
    scene->addMesh(node, connector);
}

connector_ptr Editor::createConnector(frame_ptr frame)
{
    using namespace rofi;
    using enum connector_type;
    connector_ptr connector;

    switch(chosen_con_type)
    {
        case fixed:
        case open:
            connector = voxel_graph->addConnector(frame, chosen_con_type);
            break;
        case rotation:
            connector = voxel_graph->addConnector(frame, chosen_con_type, generateAxisDirection(), scene->getHighlightDirection());
            addRotationConnectorSides(connector);
            // showAxis();
            break;
        case shared_rotation:
            connector = voxel_graph->addConnector(frame, chosen_con_type, scene->getHighlightDirection());
            break;
    }

    return connector;
}

node_ptr Editor::createConnectorNode(connector_ptr connector)
{
    auto node = scene->addNode(connector->getFrame());
    node->addObject(connector);

    return node;
}

void Editor::addRotationConnectorSides(connector_ptr connector)
{
    auto rot_con = std::dynamic_pointer_cast<rofi::RotationConnector>(connector);
    ASSUMPTION(rot_con);
    auto fst_node = createConnectorNode(rot_con->getBoundConnectors().first.lock());
    auto snd_node = createConnectorNode(rot_con->getBoundConnectors().second.lock());
    addConnectorMesh(fst_node);
    addConnectorMesh(snd_node);
}

void Editor::modifyRotationConnector(connector_ptr connector)
{
    auto rot_con = std::dynamic_pointer_cast<rofi::RotationConnector>(connector);
    ASSUMPTION(rot_con);

    rot_con->setSemanticType(chosen_con_type);
    auto con_node = findConnectorNode(rot_con);
    changeRotationConnectorMesh(con_node, scene->getHighlightDirection());

    voxel_graph->joinImplicit();

    scene->manageSelection(con_node);
    scene->manageHighlight(scene->getHighlightDirection(), con_node);

}

void Editor::changeRotationConnectorMesh(node_ptr node, glm::vec3 direction)
{
    // MTO DO: use direction to add connectors on non-head sides
    using enum rofi::connector_type;

    mesh_ptr mesh;

    for (auto object : node->getObjects())
    {
        mesh = std::dynamic_pointer_cast<Mesh>(object);
        if (mesh)
            break;
    }

    glm::vec3 color;
    switch(chosen_con_type)
    {
        case fixed:
            color = glm::vec3(1.0f, 0.0f, 0.0f);
            break;
        case open: 
            color = glm::vec3(0.0f, 0.0f, 1.0f);
            break;
        default:
            ASSUMPTION(false);
            color = glm::vec3(0.0f, 0.0f, 0.0f);
    }
    mesh->setColor(color);
}

node_ptr Editor::findConnectorNode(connector_ptr connector)
{
    for (auto &node : scene->getScene())
    {
        for (auto &object : node->getObjects())
        {
            if (std::dynamic_pointer_cast<rofi::Connector>(object) == connector)
                return node;
        }
    }

    return nullptr;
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

    auto local_direction = getNewItemLocalDirection();

    auto new_item_frame = createVoxelFrame(connector);
    if (connector->isEmpty() & !check_grid_alignment(new_item_frame))
    {
        setError("Cannot add voxel there - not grid aligned");
        return;
    }

    auto voxel = createVoxel(new_item_frame);
    auto node = createVoxelNode(voxel);
    addVoxelMesh(node);

    // NOTE: The tiny little '-' very important here
    voxel_graph->join(connector, -local_direction, voxel);
    voxel_graph->joinImplicit();

    scene->manageSelection(node);
    scene->manageHighlight(glm::vec3(), nullptr);
}

node_ptr Editor::addVoxelAtPosition(frame_ptr frame)
{
    if (!voxel_graph->cellAvailable(frame))
    {
        setError("Cell occupied");
        return nullptr;
    }

    auto voxel = createVoxel(frame);
    auto node = createVoxelNode(voxel);
    addVoxelMesh(node);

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
        setError("To add a voxel, you must select a connector to add it to");
        return false;
    }

    auto connector = getConnector(scene->getSelection());
    if (connector->isFull())
    {
        setError("Connector already has 2 connections");
        return false;
    }

    auto con_type = connector->getType(false);
    using enum rofi::connector_type;
    switch(con_type)
    {
        case shared_rotation:
            setError("Invalid connector selected");
            return false;
        case empty:
            setError("Cannot connect Voxel to an empty connector");
            return false;
        case rotation:
            ASSUMPTION(false);
            break;
        case open:
            if (connector->isEmpty())
                return true;
        case fixed:
        {
            ASSUMPTION(!connector->isEmpty());
            auto local_direction = getNewItemLocalDirection();
            auto other_voxel = connector->getOppositeConnection().lock();
            /* CHECK IF NEW VOXEL IS BEING ADDED OPPOSITE OF THE OTHER ONE */
            if (!other_voxel->isConnectedAt(local_direction)
                || other_voxel->getConnectorAt(local_direction).lock() != connector)
            {
                setError("Wrong side of the connector selected - not opposite of a voxel");
                return false;
            }
            break;
        }
    }

    return true;
}

frame_ptr Editor::createVoxelFrame(connector_ptr connector)
{
    /* Local (in connector space) position */
    auto position = getNewItemLocalDirection() * 0.5f;
    /* Rotation */
    position = connector->getFrame()->getRotationMatWorld() * glm::vec4(position, 1.0f);
    /* Translation */
    position += connector->getFrame()->getPositionWorld();

    auto rotation = connector->getFrame()->getRotationWorld();
    Frame frame(position, rotation);
    return std::make_shared<Frame>(frame);
}

void Editor::addVoxelMesh(node_ptr node)
{
    using namespace shapes;
    // Mesh voxel = Mesh(voxel_cube_vertices, lit_cube_indices, lit_cube_normals);
    // scene->addMesh(node, voxel);
    scene->addMesh(node, voxel_mesh);
}

voxel_ptr Editor::createVoxel(frame_ptr frame)
{
    using namespace rofi;
    auto voxel = voxel_graph->addVoxel(frame);
    
    return voxel;
}

node_ptr Editor::createVoxelNode(voxel_ptr voxel)
{
   auto node = scene->addNode(voxel->getFrame());
   node->addObject(voxel);

   return node;
}

void Editor::removeConnector()
{
    auto selection = scene->getSelection();
    if (!isConnector(selection))
    {
        setError("Select a connector to remove");
        return;
    }

    /* REMOVE CONNECTOR FROM VOXEL_GRAPH */
    auto connector = getConnector(selection);
    voxel_graph->disjoinAll(connector);
    voxel_graph->removeConnector(connector);

    auto rot_con = std::dynamic_pointer_cast<rofi::RotationConnector>(connector);
    if (rot_con)
    {
        scene->removeNode(findConnectorNode(rot_con->getBoundConnectors().first.lock()));
        scene->removeNode(findConnectorNode(rot_con->getBoundConnectors().second.lock()));
    }

    scene->removeNode(selection);
    scene->manageSelection(nullptr);
    scene->manageHighlight(glm::vec3(), nullptr);
}

void Editor::removeVoxel()
{
    auto selection = scene->getSelection();
    if (!isVoxel(selection))
    {
        setError("Select a voxel to remove");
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
            if (!con)
                continue;

            if (!voxel_graph->contains(con))
                to_remove_nodes.emplace_back(node);
            else if (con->isStranded())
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
    for (auto &con : to_remove_connectors)
        voxel_graph->disjoinAll(con);

    voxel_graph->removeConnectors(to_remove_connectors);

    for (auto &node : to_remove_nodes)
        scene->removeNode(node);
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
