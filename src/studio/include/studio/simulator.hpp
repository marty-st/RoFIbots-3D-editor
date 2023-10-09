#ifndef STUDIO_SIMULATOR_HPP_INCLUDED
#   define STUDIO_SIMULATOR_HPP_INCLUDED

#   include <osi/simulator.hpp>

#include <common/frame.hpp>
#include <common/objectbase.hpp>
#include <common/node.hpp>
#include <controls/cam_control.hpp>
#include <controls/obj_control.hpp>
#include <editor/scene.hpp>
#include <gfx/camera.hpp>
#include <gfx/light.hpp>
#include <gfx/mesh.hpp>
#include <gfx/shader.hpp>
#include <utils/math.hpp>

#include <map>
#include <memory>
#include <vector>

namespace studio {

using mesh_ptr = std::shared_ptr<Mesh>;
using camera_ptr = std::shared_ptr<Camera>;
using frame_ptr = std::shared_ptr<Frame>;
using node_ptr = std::shared_ptr<Node>;
using obj_control_ptr = std::shared_ptr<ObjectController>;
using cam_control_ptr = std::shared_ptr<CameraController>;
using light_ptr = std::shared_ptr<Light>;
using scene_ptr = std::shared_ptr<Scene>;
using shader_ptr = std::shared_ptr<Shader>;

enum class state { select, move, rotate, plus };

struct Simulator : public osi::Simulator
{
    Simulator();
    ~Simulator();

    void update() override;
    void present() override;
    
    void processInput();

    std::pair<glm::vec3, glm::vec3> getPickRay();

    void selectObject();
    void rotateObject();
    void moveObject();
    void addObject();
    void processMouse();

private:    
    bool editor_running = false;

    /* CONTROLS */
    int object_ctrl_type = 0;
    int active_camera_type = 0;

    state control_state = state::select;

    bool object_moving = false;
    glm::vec3 prev_plane_intersect;

    std::vector<obj_control_ptr> obj_controls;
    std::vector<cam_control_ptr> cam_controls;

    /* SCENE */
    scene_ptr scene = std::make_shared<Scene>();

    /* SHADERS */
    std::map<std::string, shader_ptr> my_shaders;
};

std::pair<float, float> intersect_axis(float ray_direction_a, float ray_position_a, float LH_first_a, float LH_second_a);
std::pair<float, float> intersect(glm::vec3 ray_position, glm::vec3 ray_direction, std::pair<glm::vec3, glm::vec3> LH);
// findIntersection uses functions 'intersect_axis' and 'intersect' and is NOT node tree compatible yet
// Also unsure if it should be a free function
node_ptr find_intersection(const std::vector<node_ptr> &scene, glm::vec3 ray_position, glm::vec3 ray_direction);

}

#endif
