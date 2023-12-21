#include <gfx/render.hpp>

#include <common/frame.hpp>
#include <gfx/camera.hpp>
#include <gfx/mesh.hpp>
#include <gfx/shader.hpp>
#include <osi/opengl.hpp>
#include <utils/assumptions.hpp>
#include <utils/math.hpp>

#include <iostream>
#include <vector>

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
        
void send_matrices_to_shader(Shader &my_shader, glm::mat4 &model, glm::mat4 &view, glm::mat4 &projection)
{
    // glGetUniformLocation CPU usage high?
    int modelLoc = glGetUniformLocation(my_shader.getID(), "model");
    ASSUMPTION(glGetError() == GL_NO_ERROR);
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    ASSUMPTION(glGetError() == GL_NO_ERROR);

    int viewLoc = glGetUniformLocation(my_shader.getID(), "view");
    ASSUMPTION(glGetError() == GL_NO_ERROR);
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
    ASSUMPTION(glGetError() == GL_NO_ERROR);

    int projectionLoc = glGetUniformLocation(my_shader.getID(), "projection");
    ASSUMPTION(glGetError() == GL_NO_ERROR);
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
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
                  glm::mat4 &view, glm::mat4 &projection,
                  const edit::Level &build_level)
{
    for (auto &node : scene)
    {
        for (auto &object : node->getObjects())
        {
            auto* obj = dynamic_cast<Mesh*>(object.get());
            if (!obj)
                continue;

            std::string shader_used = obj->getShaderType();
            my_shaders[shader_used]->use();
            my_shaders[shader_used]->setVec3("objectColor",obj->getColor());

            if (shader_used == "lit")
            {
                // FTO DO: enum promennych z shaderu
                // Currently 1 light only
                my_shaders[shader_used]->setVec3("lightColor", lights[0]->getColor());
                my_shaders[shader_used]->setVec4("lightPos", lights[0]->getPosition());
                // std::cout << "w: " << glm::value_ptr(lights[0]->getPosition())[3] << std::endl;
                my_shaders[shader_used]->setVec3("viewPos", camera->getFrame()->getPosition());
            }
            // if (shader_used == "basic") ...
            
            // FTO DO: children maji relativni frame vuci parentum
            glm::mat4 model = node->getFrame()->getModelMatLocal();

            send_matrices_to_shader(*my_shaders[shader_used], model, view, projection);

            obj->getVAO()->bind();

            // glPolygonMode(GL_FRONT_AND_BACK, node_in_active(camera, node->getFrame(), build_level) ? GL_FILL : GL_LINE);

            if (!obj->getIndices().empty())
            {
                glDrawElements(obj->getDrawMode(),
                               static_cast<GLsizei>(obj->getIndices().size()), 
                               GL_UNSIGNED_INT, 
                               0);
                ASSUMPTION(glGetError() == GL_NO_ERROR);
            }
            else
            {
                glDrawArrays(obj->getDrawMode(),
                             0,
                             static_cast<GLsizei>(obj->getVertices().size()));
                ASSUMPTION(glGetError() == GL_NO_ERROR);
            }
            
        }

        draw_objects(my_shaders, lights, camera, node->getChildren(), view, projection, build_level);
    }
}

void gfx_draw(std::map<std::string, shader_ptr> &my_shaders, 
              std::vector<light_ptr> lights,
              camera_ptr camera,
              const std::vector<node_ptr> &scene,
              const edit::Level &build_level)
{
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    ASSUMPTION(glGetError() == GL_NO_ERROR);

    glViewport(0, 0, static_cast<GLsizei>(camera->getWindowSize().x), static_cast<GLsizei>(camera->getWindowSize().y));
    ASSUMPTION(glGetError() == GL_NO_ERROR);

    /* -------------------- Transformation examples --------------------*/
    // glm::mat4 transform = glm::mat4(1.0f);
    // transform = glm::rotate(transform, glm::radians(90.0f), glm::vec3(0.0, 0.0, 1.0));
    // transform = glm::scale(transform, glm::vec3(0.5, 0.5, 0.5));
    // model = glm::rotate(model, glm::radians(-55.0f), glm::vec3(1.0f, 0.0f, 0.0f));
    //
    // glm::mat4 view = glm::mat4(1.0f);
    // note that we’re translating the scene in the reverse direction
    // view = glm::translate(view, glm::vec3(0.0f, 0.0f, -3.0f));
    //
    // view = glm::lookAt(glm::vec3(0.0f, 0.0f, 3.0f),
    //                    glm::vec3(0.0f, 0.0f, 0.0f),
    //                    glm::vec3(0.0f, 1.0f, 0.0f));
    /* ---------------------------------------------------------------- */

    glm::mat4 view = get_view_matrix(camera);
    glm::mat4 projection = get_projection_matrix(camera);

    glEnable(GL_DEPTH_TEST);
    ASSUMPTION(glGetError() == GL_NO_ERROR);

    ASSUMPTION(glGetError() == GL_NO_ERROR);

    /* DRAW OBJECTS */
    draw_objects(my_shaders, lights, camera, scene, view, projection, build_level);
}
