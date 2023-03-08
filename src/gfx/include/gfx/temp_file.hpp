#ifndef TEMP_FILE_INCLUDED
#define TEMP_FILE_INCLUDED

#include <studio/simulator.hpp>
#include <osi/opengl.hpp>
#include <osi/gui.hpp>
#include <gfx/temp_file.hpp>
#include <gfx/shader.h>
#include <glad/glad.h>
#include <iostream>

Shader create_shader_program();
bool create_buffer(unsigned int &VAO, unsigned int &VBO, unsigned int &EBO);
void gfx_draw(Shader myShader, unsigned int &VAO);

#endif