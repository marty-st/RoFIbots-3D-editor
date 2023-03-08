#ifndef TEMP_FILE_INCLUDED
#define TEMP_FILE_INCLUDED

#include <studio/simulator.hpp>
#include <osi/opengl.hpp>
#include <osi/gui.hpp>
#include <gfx/temp_file.hpp>
#include <gfx/shader.h>
#include <glad/glad.h>
#include <iostream>

bool create_shader_program(unsigned int &shaderProgram);
bool create_buffer(unsigned int &VAO, unsigned int &VBO);

#endif