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
    Camera camera;
    // Object object; // TO DO: vector of objects
    std::vector<object_ptr> objects;

    Frame cam_frame;
    // Frame obj_frame;
    std::vector<frame_ptr> obj_frames;

    CameraController cam_control;
    // ObjectController obj_control;
    std::vector<obj_control_ptr> obj_controls;

    std::vector<shader_ptr> myShaders;
};

}

#endif
