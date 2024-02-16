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

void send_buffer_data(GLuint buffer_name, GLsizei size, const void *data);

void setup_camera_buffer(OpenGLContext &gfx_context, camera_ptr camera)
{
    gfx_context.camera_ubo.view = get_view_matrix(camera);
    gfx_context.camera_ubo.projection = get_projection_matrix(camera);
    gfx_context.camera_ubo.position = glm::vec4(camera->getFrame()->getPosition(), 1.0f);
}

void setup_buffers(OpenGLContext &gfx_context, camera_ptr camera)
{
    setup_camera_buffer(gfx_context, camera);
    send_buffer_data(gfx_context.camera_buffer, sizeof(CameraUBO), &gfx_context.camera_ubo);
}

void setup_shader_basic(std::map<std::string, shader_ptr> &my_shaders, const OpenGLContext &gfx_context)
{
    my_shaders["basic"]->setMat4(SHD_VIEW_MAT, gfx_context.camera_ubo.view);
    my_shaders["basic"]->setMat4(SHD_PROJ_MAT, gfx_context.camera_ubo.projection);
}

void setup_shader_lit(std::map<std::string, shader_ptr> &my_shaders, const OpenGLContext &gfx_context)
{
    my_shaders["lit"]->setUBO(SHD_CAMERA, gfx_context.camera_buffer);
}

void setup_shader(std::map<std::string, shader_ptr> &my_shaders, const std::string &name, const OpenGLContext &gfx_context)
{
    ASSUMPTION(my_shaders.contains(name));

    if (name == "basic")
        setup_shader_basic(my_shaders, gfx_context);
    else if (name == "lit")
        setup_shader_lit(my_shaders, gfx_context);
}

void send_buffer_data(GLuint buffer_name, GLsizei size, const void *data)
{
    glNamedBufferSubData(buffer_name, 0, size, data);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}

void send_mesh_data_basic_shader(const shader_ptr &shader_program, const OpenGLContext &gfx_context, mesh_ptr mesh, std::vector<light_ptr> lights)
{
    shader_program->setVec3(SHD_OBJECT_COLOR, mesh->getColor());
}

void send_mesh_data_lit_shader(const shader_ptr &shader_program, const OpenGLContext &gfx_context, mesh_ptr mesh, std::vector<light_ptr> lights)
{
    send_buffer_data(gfx_context.material_buffer, sizeof(Material), &mesh->getMaterial());
    shader_program->setUBO(SHD_OBJECT_MATERIAL, gfx_context.material_buffer);

    // Currently 1 light only
    shader_program->setVec3(SHD_LIGHT_COLOR, lights[0]->getColor());
    shader_program->setVec4(SHD_LIGHT_POS, lights[0]->getPosition());
}


void send_mesh_data(const std::pair<std::string, shader_ptr> &shader, const OpenGLContext &gfx_context, mesh_ptr mesh, std::vector<light_ptr> lights)
{
    const auto &[shader_name, shader_program] = shader;
    if (shader_name == "basic")
        send_mesh_data_basic_shader(shader_program, gfx_context, mesh, lights);
    else if (shader_name == "lit")
        send_mesh_data_lit_shader(shader_program, gfx_context, mesh, lights);
}

bool node_in_active(camera_ptr camera, frame_ptr frame, const edit::Level &build_level) // will be more complicated in the future
{
    if (camera->isPerspective())
        return true;
    return frame->getPosition()[build_level.getActiveIndex()] == build_level.getActive();
}

void draw_objects(const std::pair<std::string, shader_ptr> &shader, std::vector<light_ptr> lights,
                  camera_ptr camera,
                  const std::vector<node_ptr> &scene,
                  const OpenGLContext &gfx_context,
                  const edit::Level &build_level)
{
    auto &[shader_name, shader_program] = shader;
    auto &camera_buffer = gfx_context.camera_buffer;
    auto material_buffer = gfx_context.material_buffer;
    auto &camera_ubo = gfx_context.camera_ubo;

    for (auto &node : scene)
    {
        for (auto &object : node->getObjects())
        {
            auto mesh = std::dynamic_pointer_cast<Mesh>(object);
            if (!mesh || shader_name != mesh->getShaderType())
                continue;

            // FTO DO: children maji relativni frame vuci parentum
            glm::mat4 model = node->getFrame()->getModelMatLocal();
            shader_program->setMat4(SHD_MODEL_MAT, model);
            
            send_mesh_data(shader, gfx_context, mesh, lights);

            // glPolygonMode(GL_FRONT_AND_BACK, node_in_active(camera, node->getFrame(), build_level) ? GL_FILL : GL_LINE);

            mesh->draw();
        }

        draw_objects(shader, lights, camera, node->getChildren(), gfx_context, build_level);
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

    setup_buffers(gfx_context, camera);

    glEnable(GL_DEPTH_TEST);
    ASSUMPTION(glGetError() == GL_NO_ERROR);

    for (auto [shader_name, shader_program] : my_shaders)
    {
        shader_program->use();
        setup_shader(my_shaders, shader_name, gfx_context);
        draw_objects(std::pair(shader_name, shader_program), lights, camera, scene, gfx_context, build_level);
    }
}
