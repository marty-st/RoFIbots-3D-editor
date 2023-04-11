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

void send_matrices_to_shader(Shader &myShader, glm::mat4 &model, glm::mat4 &view, glm::mat4 &projection);
void gfx_draw(Shader &myShader, 
              Camera &camera, std::vector<Object> &objects, 
              Frame &cam_frame, std::vector<Frame> &obj_frames, 
              CameraController &cam_control, std::vector<ObjectController> &obj_controls);

#endif