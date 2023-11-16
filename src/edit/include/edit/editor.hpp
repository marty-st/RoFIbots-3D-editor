#ifndef EDITOR_INCLUDED
#define EDITOR_INCLUDED

#include <controls/control_hub.hpp>
#include <edit/scene.hpp>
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

using ctrlhub_ptr = std::shared_ptr<ControlHub>;
using scene_ptr = std::shared_ptr<Scene>;

using connector_ptr = std::shared_ptr<rofi::Connector>;
using voxel_ptr = std::shared_ptr<rofi::Voxel>;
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


class Editor
{
    bool editor_running = false;
    state control_state = state::select;
    Level build_level;

    bool object_moving = false;
    glm::vec3 prev_plane_intersect;

    const osi::Keyboard &keyboard;
    const osi::Mouse &mouse;
    const osi::Timer &timer;
    const osi::Window &window;

    voxel_graph_ptr voxel_graph;

public:
    Editor(const osi::Keyboard &_keyboard,
           const osi::Mouse &_mouse,
           const osi::Timer &_timer,
           const osi::Window &_window,
           voxel_graph_ptr _voxel_graph)
            : keyboard{_keyboard}, mouse{_mouse}, timer{_timer}, window{_window}, voxel_graph{_voxel_graph} {}

    bool &getEditorRunning() {return editor_running; }
    bool isRunning() const { return editor_running; }
    void setRunning(bool _editor_running) { editor_running = _editor_running; }

    state &getControlState() { return control_state; }
    const Level &getLevel() { return build_level; }

    bool isObjectMoving() const { return object_moving; }
    void setObjectMoving(bool _object_moving) { object_moving = _object_moving; } 

    glm::vec3 getPrevPlaneIntersect() const { return prev_plane_intersect; }
    void setPrevPlaneIntersect(glm::vec3 _prev_plane_intersect) { prev_plane_intersect = _prev_plane_intersect; }

    void doObjectAction(scene_ptr scene, ctrlhub_ptr controls);
    void changeOrthoCamAxes(scene_ptr scene, ctrlhub_ptr controls);
    void changeLevel(scene_ptr scene, ctrlhub_ptr controls);

    void adjustGridPosition(scene_ptr scene, ctrlhub_ptr controls, glm::vec3 position);
    void adjustGridRotation(scene_ptr scene, ctrlhub_ptr controls, glm::quat rotation);

    bool isVoxel(node_ptr selection) const;
    bool isConnector(node_ptr selection) const;

    voxel_ptr getVoxel(node_ptr selection);
    connector_ptr getConnector(node_ptr selection);

    void selectObject(scene_ptr scene, ctrlhub_ptr controls);
    void rotateObject(scene_ptr scene, ctrlhub_ptr controls);
    void moveObject(scene_ptr scene, ctrlhub_ptr controls);
    void addObject(scene_ptr scene, ctrlhub_ptr controls);

    void addConnector(scene_ptr scene);
    bool checkConnectorRequest(scene_ptr scene);
    frame_ptr createConnectorFrame(scene_ptr scene);
    void addConnectorMesh(scene_ptr scene, node_ptr node);
    connector_ptr createConnector(scene_ptr scene, node_ptr node);

    void addVoxel(scene_ptr scene);
    node_ptr addVoxelAtPosition(scene_ptr scene, frame_ptr frame);
    node_ptr addVoxelAtPosition(scene_ptr scene, glm::vec3 position);
    bool checkVoxelRequest(scene_ptr scene);
    frame_ptr createVoxelFrame(scene_ptr scene, voxel_ptr other_voxel);
    void addVoxelMesh(scene_ptr scene, node_ptr node);
    voxel_ptr createVoxel(scene_ptr scene, node_ptr node);

    void removeConnector(scene_ptr scene);
    void removeVoxel(scene_ptr scene);

    void seekOrphans(scene_ptr scene,
                     std::vector<node_ptr> &to_remove_nodes, 
                     std::vector<connector_ptr> &to_remove_connectors);
    void destroyOrphans(scene_ptr scene, 
                        const std::vector<node_ptr> &to_remove_nodes, 
                        const std::vector<connector_ptr> &to_remove_connectors);
    void seekAndDestroyOrphans(scene_ptr scene);

};

}

#endif