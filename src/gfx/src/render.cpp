#include <gfx/render.hpp>

#include <common/frame.hpp>
#include <gfx/camera.hpp>
#include <gfx/constants.hpp>
#include <gfx/mesh.hpp>
#include <gfx/shader.hpp>
#include <osi/opengl.hpp>
#include <utils/assumptions.hpp>
#include <utils/math.hpp>

#include <iostream>
#include <vector>

OpenGLContext::OpenGLContext()
{
    glCreateBuffers(1, &material_buffer);
    glNamedBufferStorage(material_buffer, sizeof(Material), 0, GL_DYNAMIC_STORAGE_BIT);

    glCreateBuffers(1, &camera_buffer);
    glNamedBufferStorage(camera_buffer, sizeof(CameraUBO), 0, GL_DYNAMIC_STORAGE_BIT);
}

std::vector<float> generate_grid_vertices(int span)
{
    std::vector<float> vertices;

    for (int i = -span; i <= span; ++i)
    {
        for(int j = 1; j >= -1; j -= 2)
        {
            vertices.emplace_back((float)i + 0.5f);
            vertices.emplace_back(0.0f);
            vertices.emplace_back((float)(span * j) + 0.5f);
        }
        for(int j = 1; j >= -1; j -= 2)
        {
            vertices.emplace_back((float)(span * j) + 0.5f);
            vertices.emplace_back(0.0f);
            vertices.emplace_back((float)i + 0.5f);
        }
    }

    return vertices;
}

std::vector<unsigned int> generate_grid_indices(int span)
{
    std::vector<unsigned int> indices;
    for (int i = 0; i < 8 * span + 4; ++i)
        indices.emplace_back(i);
    return indices;
}
        
void send_matrices_to_shader(shader_ptr my_shader, const glm::mat4 &model, const glm::mat4 &view, const glm::mat4 &projection)
{
    ASSUMPTION(glGetError() == GL_NO_ERROR);
    glProgramUniformMatrix4fv(my_shader->getID(), SHD_MODEL_MAT, 1, GL_FALSE, glm::value_ptr(model));
    ASSUMPTION(glGetError() == GL_NO_ERROR);

    ASSUMPTION(glGetError() == GL_NO_ERROR);
    glProgramUniformMatrix4fv(my_shader->getID(), SHD_VIEW_MAT, 1, GL_FALSE, glm::value_ptr(view));
    ASSUMPTION(glGetError() == GL_NO_ERROR);

    ASSUMPTION(glGetError() == GL_NO_ERROR);
    glProgramUniformMatrix4fv(my_shader->getID(), SHD_PROJ_MAT, 1, GL_FALSE, glm::value_ptr(projection));
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}

glm::mat4 get_view_matrix(camera_ptr camera)
{
    return glm::lookAt(camera->getFrame()->getPosition(), 
                       camera->getFrame()->getPosition() + -camera->getFrame()->getRotationAxisZ(), 
                       glm::vec3(0.0f, 1.0f, 0.0f));
}

glm::mat4 get_projection_matrix(camera_ptr camera)
{
    return camera->isPerspective() ? 
            glm::perspective(glm::radians(camera->getFOV()), 
                             camera->getWindowSize().x / camera->getWindowSize().y, 
                             0.1f, 
                             100.0f) 
            : 
            glm::ortho(-camera->getWindowSize().x / 2.0f / 128.0f, camera->getWindowSize().x / 2.0f / 128.0f, 
                       -camera->getWindowSize().y / 2.0f / 128.0f, camera->getWindowSize().y / 2.0f / 128.0f,
                       0.1f,
                       100.0f);
}

bool node_in_active(camera_ptr camera, frame_ptr frame, const edit::Level &build_level) // will be more complicated in the future
{
    if (camera->isPerspective())
        return true;
    return frame->getPosition()[build_level.getActiveIndex()] == build_level.getActive();
}

void draw_objects(std::map<std::string, shader_ptr> &my_shaders, std::vector<light_ptr> lights,
                  camera_ptr camera,
                  const std::vector<node_ptr> &scene,
                  const OpenGLContext &gfx_context,
                  const edit::Level &build_level)
{
    auto &camera_buffer = gfx_context.camera_buffer;
    auto material_buffer = gfx_context.material_buffer;
    auto &camera_ubo = gfx_context.camera_ubo;
    for (auto &node : scene)
    {
        for (auto &object : node->getObjects())
        {
            auto mesh = std::dynamic_pointer_cast<Mesh>(object);
            if (!mesh)
                continue;

            std::string shader_used = mesh->getShaderType();
            my_shaders[shader_used]->use();

            // FTO DO: children maji relativni frame vuci parentum
            glm::mat4 model = node->getFrame()->getModelMatLocal();

            if (shader_used == "basic")
            {
                my_shaders[shader_used]->setVec3(SHD_OBJECT_COLOR, mesh->getColor());
                send_matrices_to_shader(my_shaders[shader_used], model, camera_ubo.view, camera_ubo.projection);
            }

            if (shader_used == "lit")
            {
                glProgramUniformMatrix4fv(my_shaders[shader_used]->getID(), SHD_MODEL_MAT, 1, GL_FALSE, glm::value_ptr(model));
                ASSUMPTION(glGetError() == GL_NO_ERROR);

                my_shaders[shader_used]->setUBO(SHD_CAMERA, camera_buffer); // TO DO: Should only happen once per frame
                glNamedBufferSubData(material_buffer, 0, sizeof(Material), &mesh->getMaterial());
                ASSUMPTION(glGetError() == GL_NO_ERROR);

                my_shaders[shader_used]->setUBO(SHD_OBJECT_MATERIAL, material_buffer);

                // Currently 1 light only
                my_shaders[shader_used]->setVec3(SHD_LIGHT_COLOR, lights[0]->getColor());
                my_shaders[shader_used]->setVec4(SHD_LIGHT_POS, lights[0]->getPosition());
                // std::cout << "w: " << glm::value_ptr(lights[0]->getPosition())[3] << std::endl;
            }
            //  ...

            // glPolygonMode(GL_FRONT_AND_BACK, node_in_active(camera, node->getFrame(), build_level) ? GL_FILL : GL_LINE);

            mesh->draw();
        }

        draw_objects(my_shaders, lights, camera, node->getChildren(), gfx_context, build_level);
    }
}

void gfx_draw(std::map<std::string, shader_ptr> &my_shaders, 
              std::vector<light_ptr> lights,
              camera_ptr camera,
              const std::vector<node_ptr> &scene,
              OpenGLContext &gfx_context,
              const edit::Level &build_level)
{
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    ASSUMPTION(glGetError() == GL_NO_ERROR);

    glViewport(0, 0, static_cast<GLsizei>(camera->getWindowSize().x), static_cast<GLsizei>(camera->getWindowSize().y));
    ASSUMPTION(glGetError() == GL_NO_ERROR);

    gfx_context.camera_ubo.view = get_view_matrix(camera);
    gfx_context.camera_ubo.projection = get_projection_matrix(camera);
    gfx_context.camera_ubo.position = glm::vec4(camera->getFrame()->getPosition(), 1.0f);
    glNamedBufferSubData(gfx_context.camera_buffer, 0, sizeof(CameraUBO), &gfx_context.camera_ubo);
    ASSUMPTION(glGetError() == GL_NO_ERROR);


    glEnable(GL_DEPTH_TEST);
    ASSUMPTION(glGetError() == GL_NO_ERROR);

    draw_objects(my_shaders, lights, camera, scene, gfx_context, build_level);
}
