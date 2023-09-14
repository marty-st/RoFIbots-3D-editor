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
#include <map>

using object_ptr = std::shared_ptr<Object>;
using camera_ptr = std::shared_ptr<Camera>;
using frame_ptr = std::shared_ptr<Frame>;
using node_ptr = std::shared_ptr<Node>;
using shader_ptr = std::shared_ptr<Shader>;
using light_ptr = std::shared_ptr<Light>;

std::vector<float> generate_grid_vertices(int span);
std::vector<unsigned int> generate_grid_indices(int span);
void send_matrices_to_shader(Shader &my_shader, glm::mat4 &model, glm::mat4 &view, glm::mat4 &projection);
glm::mat4 get_view_matrix(camera_ptr camera);
glm::mat4 get_projection_matrix(camera_ptr camera);

void gfx_draw(std::map<std::string, shader_ptr> &my_shaders, 
              std::vector<light_ptr> lights,
              camera_ptr camera,
              std::vector<node_ptr> &scene);

#endif