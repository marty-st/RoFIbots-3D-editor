#ifndef RENDER_INCLUDED
#define RENDER_INCLUDED

#include <studio/simulator.hpp>
#include <osi/opengl.hpp>
#include <osi/gui.hpp>

#include <glad/glad.h>
#include <gfx/shader.hpp>
#include <gfx/render.hpp>
#include <iostream>

void get_vertices(float const*& vertices, unsigned int &size);
void get_indices(unsigned int const*& indices, unsigned int &size);
bool create_buffer(VAO &VAO, VBO &VBO, EBO &EBO);
void gfx_draw(Shader &myShader, VAO &VAO, Camera camera);

#endif