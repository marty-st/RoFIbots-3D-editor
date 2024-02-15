#ifndef RENDER_INCLUDED
#define RENDER_INCLUDED

#include <common/frame.hpp>
#include <common/node.hpp>
#include <edit/editor.hpp>
#include <gfx/camera.hpp>
#include <gfx/light.hpp>
#include <gfx/material.hpp>
#include <gfx/mesh.hpp>
#include <gfx/shader.hpp>

#include <iostream>
#include <map>
#include <vector>

using mesh_ptr = std::shared_ptr<Mesh>;
using camera_ptr = std::shared_ptr<Camera>;
using shader_ptr = std::shared_ptr<Shader>;
using light_ptr = std::shared_ptr<Light>;

struct CameraUBO
{
    glm::mat4 view;
    glm::mat4 projection;
    glm::vec4 position;
};

struct OpenGLContext
{
    GLuint camera_buffer;
    GLuint material_buffer;

    CameraUBO camera_ubo;

    OpenGLContext();
};

std::vector<float> generate_grid_vertices(int span);
std::vector<unsigned int> generate_grid_indices(int span);
void send_matrices_to_shader(Shader &my_shader, glm::mat4 &model, glm::mat4 &view, glm::mat4 &projection);
glm::mat4 get_view_matrix(camera_ptr camera);
glm::mat4 get_projection_matrix(camera_ptr camera);

void gfx_draw(std::map<std::string, shader_ptr> &my_shaders, 
              std::vector<light_ptr> lights,
              camera_ptr camera,
              const std::vector<node_ptr> &scene,
              OpenGLContext &gfx_context,
              const edit::Level &build_level);

#endif