#ifndef RENDER_INCLUDED
#define RENDER_INCLUDED

#include <studio/simulator.hpp>
#include <osi/opengl.hpp>
#include <osi/gui.hpp>

#include <glad/glad.h>
#include <gfx/shader.hpp>
#include <gfx/render.hpp>
#include <iostream>

Shader create_shader_program();
void get_vertices(float*& vertices, unsigned int &size);
void get_indices(unsigned int*& indices, unsigned int &size);
bool create_buffer(unsigned int &VAO, unsigned int &VBO, unsigned int &EBO);
void gfx_draw(Shader &myShader, VAO &VAO);

#endif