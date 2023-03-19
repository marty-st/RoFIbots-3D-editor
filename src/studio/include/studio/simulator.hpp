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
#include <gfx/shader.hpp>
#include <gfx/render.hpp>
#include <iostream>

namespace studio {

struct Simulator : public osi::Simulator
{
    Simulator();
    ~Simulator();

    void update() override;
    void present() override;
    void process_input();
    void process_mouse();



    private:
    //unsigned int VBO, VAO, EBO; //predelat na vlastni tridy + procedural gen
    
    VAO myVAO;
    VBO myVBO;
    EBO myEBO;

    Camera camera;
    int prev_mouse_x;
    int prev_mouse_y;
    const uint8_t* keyboard;


    Shader myShader;
};

}

#endif
