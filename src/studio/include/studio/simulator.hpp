#ifndef STUDIO_SIMULATOR_HPP_INCLUDED
#   define STUDIO_SIMULATOR_HPP_INCLUDED

#   include <osi/simulator.hpp>
#   include <utils/math.hpp>

#include <osi/opengl.hpp>
#include <osi/gui.hpp>
#include <SDL2/SDL.h>

#include <glad/glad.h>
#include <gfx/vao.hpp>
#include <gfx/vbo.hpp>
#include <gfx/ebo.hpp>
#include <gfx/camera.hpp>
#include <gfx/objectbase.hpp>
#include <gfx/object.hpp>
#include <gfx/frame.hpp>
#include <gfx/light.hpp>
#include <gfx/node.hpp>
#include <gfx/cam_control.hpp>
#include <gfx/obj_control.hpp>
#include <gfx/shader.hpp>
#include <gfx/render.hpp>
#include <iostream>
#include <memory>
#include <vector>
#include <map>

namespace studio {

using object_ptr = std::shared_ptr<Object>;
using camera_ptr = std::shared_ptr<Camera>;
using frame_ptr = std::shared_ptr<Frame>;
using node_ptr = std::shared_ptr<Node>;
using obj_control_ptr = std::shared_ptr<ObjectController>;
using cam_control_ptr = std::shared_ptr<CameraController>;
using light_ptr = std::shared_ptr<Light>;
using shader_ptr = std::shared_ptr<Shader>;

enum class state { select, move, rotate, plus };

struct Simulator : public osi::Simulator
{
    Simulator();
    ~Simulator();

    void update() override;
    void present() override;

    std::string state_to_str();
    void showUI();

    void find_lights(const std::vector<node_ptr> &scene);
    void find_cameras(const std::vector<node_ptr> &scene);
    void create_scene();
    void process_input();

    void add_ray(glm::vec3 rayPosition, glm::vec3 rayDirection);
    void add_selection_AABB(node_ptr node);
    void add_pre_add_AABB(node_ptr node, Frame position);

    std::pair<float, float> intersect_axis(float rayDirection_a, float rayPosition_a, float LH_first_a, float LH_second_a);
    std::pair<float, float> intersect(glm::vec3 rayPosition, glm::vec3 rayDirection, std::pair<glm::vec3, glm::vec3> LH);
    node_ptr find_intersection(glm::vec3 rayPosition, glm::vec3 rayDirection); // Not node tree compatible
    std::pair<glm::vec3, glm::vec3> get_pick_ray();
    void manage_selection(node_ptr nearest_node); // Not node tree compatible

    void remove_node(node_ptr node);
    void change_draw_mode(node_ptr node, unsigned int mode);

    void select_object();
    void rotate_object();
    void move_object(); // TO DO
    void add_object();
    void process_mouse();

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
    std::vector<node_ptr> scene;
    node_ptr selection;
    node_ptr selection_AABB;
    node_ptr pre_add_AABB;

    std::vector<light_ptr> lights;

    std::vector<camera_ptr> cameras;
    std::vector<camera_ptr> active_cameras;

    /* SHADERS */
    std::map<std::string, shader_ptr> myShaders;
};

}

#endif
