#ifndef EDITOR_INCLUDED
#define EDITOR_INCLUDED

#include <controls/control_hub.hpp>
#include <edit/scene.hpp>
#include <gfx/mesh.hpp>
#include <osi/keyboard.hpp>
#include <osi/mouse.hpp>
#include <osi/timer.hpp>
#include <osi/window.hpp>
#include <rofi/connector.hpp>
#include <rofi/voxel.hpp>
#include <rofi/voxel_graph.hpp>
#include <utils/math.hpp>

#include <array>
#include <memory>
#include <string>

using ctrlhub_ptr = std::shared_ptr<ControlHub>;
using scene_ptr = std::shared_ptr<Scene>;

using connector_ptr = std::shared_ptr<rofi::Connector>;
using voxel_ptr = std::shared_ptr<rofi::Voxel>;
using voxel_weak_ptr = std::weak_ptr<rofi::Voxel>;
using voxel_graph_ptr = std::shared_ptr<rofi::VoxelGraph>;

namespace edit
{

    enum class state { select, move, rotate, plus };

class Level
{
    glm::vec3 axes = {0.0f, 0.0f, 0.0f};

    std::uint8_t active = 2;

public:
    Level() = default;
    Level(glm::vec3 _axes, std::uint8_t _active) : axes{_axes}, active{_active} {}
    std::uint8_t getActiveIndex() const { return active; }
    float getActive() const { return axes[active]; }
    float getX() { return axes[0]; }
    float getY() { return axes[1]; }
    float getZ() { return axes[2]; }
    glm::vec3 getAll() const { return axes; }

    void setActiveIndex(std::uint8_t index) { active = index; }
    void setActiveX() { active = 0; }
    void setActiveY() { active = 1; }
    void setActiveZ() { active = 2; }

    Level& operator++() { ++axes[active]; return *this; }
    Level& operator--() { --axes[active]; return *this; }
    glm::vec3 operator-(const Level &other) { return axes - other.axes; }
};

class UIData
{
public:
    bool help = false;
    bool face_highlight = false;
    bool remove_connector = false;
    bool remove_voxel = false;
    bool add_connector = false;
    bool add_voxel = false;
    
    connector_ptr connector;
    voxel_ptr voxel;

    /* Ref. variables, need to be initialized in constructor */
    state &control_state;
    rofi::connector_type &chosen_con_type;
    bool &voxel_selected;
    bool &connector_selected;
    bool &primary_axis;

    std::string &error_msg;
    double &error_start_second;

    UIData(state &_control_state, rofi::connector_type &_chosen_con_type, bool &_connector_selected, bool &_voxel_selected,
           std::string &_error_msg, double &_error_start_second, bool &_primary_axis)
    : 
    control_state{_control_state},
    chosen_con_type{_chosen_con_type},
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
    state control_state = state::select;
    rofi::connector_type chosen_con_type = rofi::connector_type::fixed;
    std::string error_msg;
    double error_start_second;
    Level build_level;
    UIData ui = UIData{control_state, chosen_con_type, connector_selected, voxel_selected, 
                       error_msg, error_start_second, primary_axis};

    bool object_moving = false;
    glm::vec3 prev_plane_intersect;

    const osi::Keyboard &keyboard;
    const osi::Mouse &mouse;
    const osi::Timer &timer;
    const osi::Window &window;

    scene_ptr scene;
    voxel_graph_ptr voxel_graph;

    mesh_ptr voxel_mesh = Mesh::loadMesh("./data/models/cube.obj");
    mesh_ptr connector_mesh = Mesh::loadMesh("./data/models/connector.obj");

public:
    Editor(const osi::Keyboard &_keyboard,
           const osi::Mouse &_mouse,
           const osi::Timer &_timer,
           const osi::Window &_window,
           scene_ptr _scene,
           voxel_graph_ptr _voxel_graph)
            : keyboard{_keyboard}, mouse{_mouse}, timer{_timer}, window{_window}, 
              scene{_scene}, voxel_graph{_voxel_graph} { voxel_mesh->setMaterial(mat::yellow_plastic); addVoxelAtPosition(glm::vec3(0.0f, 0.0f, 0.0f)); }

    bool &getEditorRunning() {return editor_running; }
    bool isRunning() const { return editor_running; }
    void setRunning(bool _editor_running) { editor_running = _editor_running; }

    bool isConnectorSelected() const { return connector_selected; }
    bool isVoxelSelected() const { return voxel_selected; }

    UIData &getUIData() { return ui; }

    void setError(std::string message);

    void manageUI();

    state &getControlState() { return control_state; }
    const Level &getLevel() { return build_level; }

    bool isObjectMoving() const { return object_moving; }
    void setObjectMoving(bool _object_moving) { object_moving = _object_moving; } 

    glm::vec3 getPrevPlaneIntersect() const { return prev_plane_intersect; }
    void setPrevPlaneIntersect(glm::vec3 _prev_plane_intersect) { prev_plane_intersect = _prev_plane_intersect; }

    void doObjectAction(ctrlhub_ptr controls);
    void changeOrthoCamAxes(ctrlhub_ptr controls);
    void changeLevel(ctrlhub_ptr controls);

    void adjustGridPosition(ctrlhub_ptr controls, glm::vec3 position);
    void adjustGridRotation(ctrlhub_ptr controls, glm::quat rotation);

    void selectObject(ctrlhub_ptr controls);
    void rotateObject(ctrlhub_ptr controls);
    void moveObject(ctrlhub_ptr controls);
    void addObject(ctrlhub_ptr controls);

    /* ROFI MANAGEMENT */

    bool isVoxel(node_ptr selection) const;
    bool isConnector(node_ptr selection) const;

    voxel_ptr getVoxel(node_ptr selection) const;
    connector_ptr getConnector(node_ptr selection) const;
    rofi::connector_type &getConnectorType() { return chosen_con_type; }
    glm::vec3 getNewItemLocalDirection() const;

    glm::vec3 generateAxisDirection();
    void showAxis();

    void addConnector();
    bool checkConnectorRequest();
    frame_ptr createConnectorFrame();
    void addConnectorMesh(node_ptr node);
    connector_ptr createConnector(frame_ptr frame);
    node_ptr createConnectorNode(connector_ptr connector);

    void addRotationConnectorSides(connector_ptr connector);

    void modifyRotationConnector(connector_ptr connector);
    void changeRotationConnectorMesh(node_ptr node, glm::vec3 direction);

    node_ptr findConnectorNode(connector_ptr connector);

    void addVoxel();
    node_ptr addVoxelAtPosition(frame_ptr frame);
    node_ptr addVoxelAtPosition(glm::vec3 position);
    bool checkVoxelRequest();
    frame_ptr createVoxelFrame(connector_ptr connector);
    void addVoxelMesh(node_ptr node);
    voxel_ptr createVoxel(frame_ptr frame);
    node_ptr createVoxelNode(voxel_ptr voxel);

    void removeConnector();
    void removeVoxel();

    void seekOrphans(std::vector<node_ptr> &to_remove_nodes, 
                     std::vector<connector_ptr> &to_remove_connectors);
    void destroyOrphans(const std::vector<node_ptr> &to_remove_nodes, 
                        const std::vector<connector_ptr> &to_remove_connectors);
    void seekAndDestroyOrphans();

};

}

#endif