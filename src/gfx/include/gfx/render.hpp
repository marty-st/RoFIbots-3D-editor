#ifndef RENDER_INCLUDED
#define RENDER_INCLUDED

#include <studio/simulator.hpp>
#include <osi/opengl.hpp>
#include <osi/gui.hpp>

#include <glad/glad.h>
#include <gfx/shader.hpp>
#include <gfx/render.hpp>
#include <iostream>
#include <vector>

Shader create_shader_program();
void gfx_draw(Shader &myShader, Camera camera, Object object);

#endif