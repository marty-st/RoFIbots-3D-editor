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
using frame_ptr = std::shared_ptr<Frame>;
using obj_control_ptr = std::shared_ptr<ObjectController>;
using shader_ptr = std::shared_ptr<Shader>;

std::vector<float> generate_grid_vertices(int span);
std::vector<unsigned int> generate_grid_indices(int span);
void send_matrices_to_shader(Shader &myShader, glm::mat4 &model, glm::mat4 &view, glm::mat4 &projection);
void gfx_draw(std::map<std::string, shader_ptr> &myShaders, 
              Camera &camera, std::vector<object_ptr> &objects, 
              Frame &cam_frame, std::vector<frame_ptr> &obj_frames, 
              CameraController &cam_control, std::vector<obj_control_ptr> &obj_controls,
              Object &grid, Frame &grid_frame);

#endif