#ifndef STUDIO_SIMULATOR_HPP_INCLUDED
#   define STUDIO_SIMULATOR_HPP_INCLUDED

#   include <osi/simulator.hpp>
#   include <utils/math.hpp>

#include <osi/opengl.hpp>
#include <osi/gui.hpp>

#include <glad/glad.h>
#include <gfx/shader.h>
#include <gfx/render.hpp>
#include <iostream>

namespace studio {

struct Simulator : public osi::Simulator
{
    unsigned int VBO, VAO, EBO;
    //unsigned int shaderProgram = glCreateProgram(); // IS THIS BETTER THAN ˇ˘ ??
    Shader myShader = create_shader_program(); // SHOULD Simulator have a Shader-class attribute?

    Simulator();

    ~Simulator();

    void update() override;
    void present() override;
};

}

#endif
