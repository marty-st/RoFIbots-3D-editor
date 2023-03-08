#ifndef STUDIO_SIMULATOR_HPP_INCLUDED
#   define STUDIO_SIMULATOR_HPP_INCLUDED

#   include <osi/simulator.hpp>
#   include <utils/math.hpp>

#include <osi/opengl.hpp>
#include <osi/gui.hpp>
#include <gfx/temp_file.hpp>
#include <gfx/shader.h>
#include <glad/glad.h>
#include <iostream>

namespace studio {

struct Simulator : public osi::Simulator
{
    unsigned int VBO, VAO;
    unsigned int shaderProgram = glCreateProgram();

    Simulator();

    ~Simulator();

    void update() override;
    void present() override;
};

}

#endif
