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
#include <gfx/object.hpp>
#include <gfx/frame.hpp>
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
using frame_ptr = std::shared_ptr<Frame>;
using obj_control_ptr = std::shared_ptr<ObjectController>;
using shader_ptr = std::shared_ptr<Shader>;

struct Simulator : public osi::Simulator
{
    Simulator();
    ~Simulator();

    void update() override;
    void present() override;
    void process_input();
    void process_mouse();

    private:    
    bool editor_running = false;
    Camera camera;
    Frame cam_frame;
    CameraController cam_control;

    std::vector<object_ptr> objects;
    std::vector<frame_ptr> obj_frames;
    std::vector<obj_control_ptr> obj_controls;

    Object grid = Object(generate_grid_vertices(100), generate_grid_indices(100), {0, -1, 0});
    Frame grid_frame = Frame({0, 0, 0});
    std::map<std::string, shader_ptr> myShaders;
};

}

#endif
