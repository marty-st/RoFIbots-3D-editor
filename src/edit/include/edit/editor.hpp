#ifndef EDITOR_INCLUDED
#define EDITOR_INCLUDED

#include <controls/control_hub.hpp>
#include <edit/scene.hpp>
#include <filein/json_loader.hpp>
#include <gfx/mesh.hpp>
#include <osi/keyboard.hpp>
#include <osi/mouse.hpp>
#include <osi/timer.hpp>
#include <osi/window.hpp>
#include <rofi/connector.hpp>
#include <rofi/module.hpp>
#include <rofi/voxel.hpp>
#include <rofi/voxel_graph.hpp>
#include <utils/math.hpp>

#include <array>
#include <memory>
#include <set>
#include <string>

using ctrlhub_ptr = std::shared_ptr<ControlHub>;
using scene_ptr = std::shared_ptr<Scene>;

using connector_ptr = std::shared_ptr<rofi::Connector>;
using voxel_ptr = std::shared_ptr<rofi::Voxel>;
using voxel_weak_ptr = std::weak_ptr<rofi::Voxel>;

namespace edit
{
    enum class phase { one, two };
    enum class mode_I { build, spectate, debug };
    enum class build_mode_I { cube, universal, pad, unknown };
    enum class mode_II { build, spectate, debug };
    enum class build_mode_II { add_module, connect_module, manipulate_module, rotate_joint };
    enum class state { select, move, rotate, plus };

class UIData
{
public:
    bool help_controls = false;
    bool face_highlight = false;
    bool vocal_error = false;
    double vocal_error_start_second;
    bool export_file_prompt = false;
    bool export_file_visible = false;
    bool save_module_prompt = false;
    bool save_module_visible = false;
    bool save_module_error = false;
    bool also_export = false;
    char name_buffer[256] = {0};
    int module_id = 0;
    
    connector_ptr connector;
    voxel_ptr voxel;

    /* Ref. variables, need to be initialized in constructor */
    phase &editor_phase;
    mode_I &editor_mode_I;
    mode_II &editor_mode_II;
    build_mode_I &editor_build_mode_I;
    build_mode_II &editor_build_mode_II;
    state &control_state;
    bool &ui_visible;

    rofi::component &chosen_component;
    rofi::connector_type &chosen_con_type;
    std::vector<rofi::component> &allowed_components;
    std::vector<module_ptr> &modules;
    module_ptr &selected_module;
    bool &voxel_selected;
    bool &connector_selected;
    bool &primary_axis;

    std::string &error_msg;
    double &error_start_second;

    UIData(phase &_editor_phase, mode_I &_editor_mode_I, mode_II &_editor_mode_II, build_mode_I &_editor_build_mode_I, build_mode_II &_editor_build_mode_II, state &_control_state, bool &_ui_visible, 
           rofi::component &_chosen_component, rofi::connector_type &_chosen_con_type, std::vector<rofi::component> &_allowed_components, std::vector<module_ptr> &_modules, module_ptr &_selected_module,
           bool &_connector_selected, bool &_voxel_selected,
           std::string &_error_msg, double &_error_start_second, bool &_primary_axis)
    :
    editor_phase{_editor_phase},
    editor_mode_I{_editor_mode_I},
    editor_mode_II{_editor_mode_II},
    editor_build_mode_I{_editor_build_mode_I},
    editor_build_mode_II{_editor_build_mode_II},
    control_state{_control_state},
    ui_visible{_ui_visible},
    chosen_component{_chosen_component},
    chosen_con_type{_chosen_con_type},
    allowed_components{_allowed_components},
    modules{_modules},
    selected_module{_selected_module},
    connector_selected{_connector_selected},
    voxel_selected{_voxel_selected},
    error_msg{_error_msg},
    error_start_second{_error_start_second},
    primary_axis{_primary_axis}
    {}
};

class Editor
{
    bool editor_running = false;
    bool connector_selected = false;
    bool voxel_selected = false;
    bool primary_axis = true;
    phase editor_phase = phase::one;
    mode_I editor_mode_I = mode_I::build;
    mode_II editor_mode_II = mode_II::build;
    build_mode_I editor_build_mode_I = build_mode_I::cube;
    build_mode_II editor_build_mode_II = build_mode_II::add_module;
    phase prev_phase = editor_phase;
    mode_I prev_mode_I = editor_mode_I;
    mode_II prev_mode_II = editor_mode_II;
    build_mode_I prev_build_mode_I = editor_build_mode_I;
    build_mode_II prev_build_mode_II = editor_build_mode_II;
    bool is_removing_module = false;
    bool is_connecting_modules = false;
    bool is_disconnecting_modules = false;
    state control_state = state::select;
    bool ui_visible = true;
    rofi::component chosen_component = rofi::component::voxel; 
    rofi::connector_type chosen_con_type = rofi::connector_type::fixed;
    std::vector<rofi::component> allowed_components = { rofi::component::voxel };
    std::string error_msg;
    double error_start_second;
    char module_type_buffer[256] = {0};

    UIData ui = UIData{editor_phase, editor_mode_I, editor_mode_II, editor_build_mode_I, editor_build_mode_II, control_state, ui_visible, 
                       chosen_component, chosen_con_type, allowed_components, modules, selected_module,
                       connector_selected, voxel_selected, 
                       error_msg, error_start_second, primary_axis};

    node_ptr hover_nearest_node = nullptr;
    node_ptr selection_previous_frame = nullptr;
    bool object_moving = false;
    glm::vec3 prev_plane_intersect = glm::vec3(0.0f);

    const osi::Keyboard &keyboard;
    const osi::Mouse &mouse;
    const osi::Timer &timer;
    const osi::Window &window;

    scene_ptr scene;
    ctrlhub_ptr controls;

    voxel_graph_ptr voxel_graph;
    std::map<build_mode_I, voxel_graph_ptr> module_type_voxel_graphs;
    voxel_graph_ptr rofiworld_voxel_graph = std::make_shared<rofi::VoxelGraph>();

    /* Modules available to be used in RofiWorld creation */
    std::vector<module_ptr> modules = import_saved_configurations();
    /* Modules present in RofiWorld with assigned id */
    std::map<module_ptr, uint64_t> modules_map;
    /* Tree of Module nodes that allows for correct render and robot motion */
    std::vector<node_ptr> rofiworld_node_tree;

    module_ptr selected_module;
    module_ptr prev_selected_module;

    std::pair<connector_ptr, connector_ptr> selected_connectors = {nullptr, nullptr};
    std::pair<glm::vec3, node_ptr> first_connector_highlights = {glm::vec3(0.0f), nullptr};
    std::pair<glm::vec3, node_ptr> second_connector_highlights = {glm::vec3(0.0f), nullptr};

    // node_ptr rofiworld_root;

    mesh_ptr voxel_mesh = Mesh::loadMesh("./data/models/rofi/cube_scaledown.obj");
    mesh_ptr body_mesh = Mesh::loadMesh("./data/models/rofi/body_rotated.obj");

    mesh_ptr fixed_connector_mesh = Mesh::loadMesh("./data/models/rofi/connector.obj", false, false);
    mesh_ptr open_connector_mesh = Mesh::loadMesh("./data/models/rofi/connector.obj", false, false);
    mesh_ptr connected_connector_mesh = Mesh::loadMesh("./data/models/rofi/connector_connected.obj", false, false);
    mesh_ptr shared_connector_mesh = Mesh::loadMesh("./data/models/rofi/connector.obj");
    mesh_ptr empty_connector_mesh = Mesh::loadMesh("./data/models/rofi/connector.obj", false, false);

    mesh_ptr empty_shoe_mesh = Mesh::loadMesh("./data/models/rofi/shoe_rotated_offset.obj", false, false);

public:
    Editor(const osi::Keyboard &_keyboard,
           const osi::Mouse &_mouse,
           const osi::Timer &_timer,
           const osi::Window &_window,
           scene_ptr _scene,
           ctrlhub_ptr _controls)
            : keyboard{_keyboard}, mouse{_mouse}, timer{_timer}, window{_window}, 
              scene{_scene}, controls{_controls}
    { 
        voxel_mesh->setMaterial(mat::yellow_plastic);
        body_mesh->setMaterial(mat::black_plastic);

        fixed_connector_mesh->setMaterial(mat::red_plastic);
        open_connector_mesh->setMaterial(mat::blue_plastic);
        connected_connector_mesh->setMaterial(mat::red_plastic);
        shared_connector_mesh->setMaterial(mat::black_plastic);
        empty_connector_mesh->setMaterial(mat::empty_material);

        empty_shoe_mesh->setMaterial(mat::yellow_plastic);

        enterPhaseOne();

        linkModulesNodes(modules);
        setModulesMesh(modules);
    }

    bool &getEditorRunning() {return editor_running; }
    bool isRunning() const { return editor_running; }
    void setRunning(bool _editor_running) { editor_running = _editor_running; }

    // bool isConnectorSelected() const { return connector_selected; }
    // bool isVoxelSelected() const { return voxel_selected; }

    UIData &getUIData() { return ui; }

    phase getPhase() const { return editor_phase; }
    mode_I getMode_I() const { return editor_mode_I; }
    mode_II getMode_II() const { return editor_mode_II; }
    build_mode_I getModuleMode() const { return editor_build_mode_I; }
    build_mode_II getRofiWorldMode() const { return editor_build_mode_II; }

    void setError(std::string message);

    void manageUI();

    state &getControlState() { return control_state; }

    bool isObjectMoving() const { return object_moving; }
    void setObjectMoving(bool _object_moving) { object_moving = _object_moving; } 

    glm::vec3 getPrevPlaneIntersect() const { return prev_plane_intersect; }
    void setPrevPlaneIntersect(glm::vec3 _prev_plane_intersect) { prev_plane_intersect = _prev_plane_intersect; }

    void update();
    void updateEnvironment();

private:
    /* VARIOUS STATE CHANGE AND SELECTION */
    void changePhase();
    void selectPhase();
    void enterPhase(const phase previous_phase);
    void enterPhaseOne();
    void enterPhaseTwo();

    void changeMode();
    void changeModeI();
    void changeModeII();
    void exitModeI(const mode_I previous_mode, const build_mode_I previous_build_mode);
    void exitBuildModeI(const build_mode_I previous_build_mode);
    void exitModeII(const mode_II previous_mode, const build_mode_II previous_build_mode);
    void selectModePhaseOne();
    void selectModePhaseTwo();

    void changeBuildModeI();
    void changeBuildModeII();
    void selectBuildModeI();
    void selectBuildModeII();

    /* DO ACTION */
    void doBuildCubeAction();
    void doBuildUniversalAction();
    void doBuildPadAction();
    void doBuildUnknownAction();

    void updateAllowedComponents();
    void updateBuildHint();
    bool checkBuildValid();
    bool checkCubeBuildValid();
    bool checkUniversalBuildValid();
    bool checkPadBuildValid();
    bool checkUnknownBuildValid();

    void doSpectateAction();
    void doDebugAction();

    /* CONTROL */
    void controlBuild();

    void controlComponentSelection();
    void controlCubeComponentSelection();
    void controlUniversalComponentSelection();
    void controlPadComponentSelection();
    void controlUnknownComponentSelection();

    void controlSpectate();
    void controlDebugSelection();

    /* EXIT */
    void exitBuild();
    void exitSpectate();

    /* GENERAL EDIT */
    void hoverOver();
    void selectObject();
    void rotateObject();
    void moveObject(node_ptr node_to_move);
    void useObjectController(node_ptr node, obj_control_ptr controller,  camera_ptr camera, glm::vec3* ray_position = nullptr, glm::vec3* ray_direction = nullptr);
    void addObject();

    /* ROFI MANAGEMENT */

    void initializeDefaultVoxelGraphs();
    void initializeCube();
    void initializeUniversal();
    void initializePad();
    void initializeUnknown();
    void setVoxelGraphToScene(voxel_graph_ptr prev_vg, voxel_graph_ptr new_vg);
    void addVoxelGraphToScene(voxel_graph_ptr vg);
    void removeVoxelGraphFromScene(voxel_graph_ptr vg);
    void resetModuleVoxelGraph(const build_mode_I type);
    void addToModules(voxel_graph_ptr vg, std::string name, std::string type);
    void removeFromModules(voxel_graph_ptr vg);
    void removeFromModules(module_ptr module);

    void convertComponentToConType();
    void setModuleTypeBuffer(const build_mode_I build_mode);
    bool isConType(rofi::component component);

    bool isVoxel(node_ptr selection) const;
    bool isConnector(node_ptr selection) const;

    voxel_ptr getVoxel(node_ptr selection) const;
    connector_ptr getConnector(node_ptr selection) const;
    rofi::connector_type &getConnectorType() { return chosen_con_type; }
    glm::vec3 getNewItemLocalDirection() const;

    glm::vec3 generateAxisDirection();

    void addConnector();
    bool checkConnectorRequest();
    bool checkConnectorRequestOnVoxel(node_ptr selection);
    bool checkConnectorRequestOnRotationConnector(node_ptr selection);
    void addConnectorMesh(node_ptr node, rofi::connector_type con_type);
    connector_ptr createConnector(node_ptr node, glm::vec3 voxel_local_direction);
    node_ptr createConnectorNode(node_ptr selection, glm::vec3 voxel_local_direction);
    node_ptr createConnectorNode(connector_ptr connector);

    void addRotationConnectorSides(connector_ptr connector);

    void modifyRotationConnector(connector_ptr connector);
    void changeRotationConnectorMesh(node_ptr node, connector_ptr connector, glm::vec3 direction);

    node_ptr findConnectorNode(connector_ptr connector);

    void addVoxel();
    node_ptr addVoxelAtPosition(node_ptr node);
    node_ptr addVoxelAtPosition(glm::vec3 position, glm::quat rotation = glm::quat(1.0f, glm::vec3(0.0f)));
    bool checkVoxelRequest();
    void addVoxelMesh(node_ptr node);
    voxel_ptr createVoxel(node_ptr node);
    node_ptr createVoxelNode(connector_ptr connector);

    void removeComponent();
    void removeConnector();
    void removeVoxel();

    void seekOrphans(std::vector<node_ptr> &to_remove_nodes, 
                     std::vector<connector_ptr> &to_remove_connectors);
    void destroyOrphans(const std::vector<node_ptr> &to_remove_nodes, 
                        const std::vector<connector_ptr> &to_remove_connectors);
    void seekAndDestroyOrphans();

    void updateRoFIMesh(const voxel_graph_ptr vg);
    void setRoFIMesh(const voxel_graph_ptr vg);
    void setVoxelMesh(const voxel_ptr voxel);
    void setConnectorMesh(const connector_ptr connector);
    void linkImportVoxelGraphToNodes(const voxel_graph_ptr vg);

    /* ROFI -- PHASE TWO */

    /* DO ACTION */
    void doAddModuleAction();
    void doConnectModuleAction();
    void updateSelectedConnectors();
    void doManipulateModuleAction();
    void controlAddModule();
    void controlConnectModule();
    void controlManipulateModule();
    void updateSelectedModule();
    void setModuleToMouse();

    /* EXIT */
    void exitBuildModeII(const build_mode_II previous_build_mode);
    void exitAddModule();
    void exitConnectModule();
    void exitManipulateModule();

    /* ADD MODULE */
    void addModule();
    void placeModule(module_ptr module);
    void setModuleToScene(module_ptr prev_module, module_ptr new_module);
    void addModuleToScene(module_ptr module);
    void removeModuleFromScene(module_ptr module);

    /* CONNECT MODULE */
    void connectModule();
    void disconnectModule();
    bool checkConnectModuleValid(const connector_ptr fst_connector, const connector_ptr snd_connector);
    void teleportModulesByConnectors(const connector_ptr source_connector, const connector_ptr destination_connector);


    /* MANIPULATE MODULE */
    void manipulateModule();
    void selectModule();
    void removeModule(module_ptr module);
    
    module_ptr getModuleWithNode(const node_ptr node, const std::map<module_ptr, uint64_t> &module_map);
    void linkModulesNodes(const std::vector<module_ptr> &modules);
    void setModulesMesh(const std::vector<module_ptr> &modules);
    void setModuleMapToScene(const std::map<module_ptr, uint64_t> &prev_module_map, const std::map<module_ptr, uint64_t> &new_module_map);
    void addModuleMapToScene(const std::map<module_ptr, uint64_t> &module_map);
    void removeModuleMapFromScene(const std::map<module_ptr, uint64_t> &module_map);
    
    /* NODE TREE REBUILD */
    void setRofiWorldNodeTreeToScene(const std::vector<node_ptr> &prev_node_tree, const std::vector<node_ptr> &new_node_tree);
    void addRofiWorldNodeTreeToScene(const std::vector<node_ptr> &node_tree);
    void removeRofiWorldNodeTreeFromScene(const std::vector<node_ptr> &node_tree);
    
    void addNodeToRofiWorldNodeTree(node_ptr node, std::vector<node_ptr> &node_tree);
    // Removes nodes from node tree with children release to top level of rofiworld_node_tree
    void removeNodeFromRofiWorldNodeTree(const node_ptr node_to_remove, std::vector<node_ptr> &node_tree);
    void extendRofiWorldNodeTree(const std::vector<node_ptr> &nodes, std::vector<node_ptr> &node_tree);

    void traverseConnectedModules(module_ptr module, std::set<module_ptr> &found_modules);

    void rebuildRofiWorldNodeTree(module_ptr module, std::vector<node_ptr> &node_tree);
    void destroyRofiWorldNodeTree(const std::set<node_ptr> &module_set_nodes, std::vector<node_ptr> &node_tree);
    void rebuildRofiWorldNodeTree(node_ptr component_node);
};

}

#endif