#include <studio/simulator.hpp>
#include <osi/opengl.hpp>
#include <osi/gui.hpp>
#include <utils/assumptions.hpp>

#include <gfx/vao.hpp>
#include <gfx/vbo.hpp>
#include <gfx/ebo.hpp>
#include <gfx/camera.hpp>
#include <gfx/object.hpp>
#include <gfx/frame.hpp>
#include <gfx/render.hpp> // Order important for compile
#include <gfx/shader.hpp>
#include <iostream>
#include <vector>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <SDL2/SDL.h>


std::vector<float> generate_grid_vertices(int span)
{
    std::vector<float> vertices;

    for (int i = -span; i <= span; ++i)
    {
        for(int j = 1; j >= -1; j -= 2)
        {
            vertices.emplace_back((float)i);
            vertices.emplace_back(0.0f);
            vertices.emplace_back((float)(span * j));
        }
        for(int j = 1; j >= -1; j -= 2)
        {
            vertices.emplace_back((float)(span * j));
            vertices.emplace_back(0.0f);
            vertices.emplace_back((float)i);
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
        
void send_matrices_to_shader(Shader &myShader, glm::mat4 &model, glm::mat4 &view, glm::mat4 &projection)
{
    int modelLoc = glGetUniformLocation(myShader.getID(), "model");
    ASSUMPTION(glGetError() == GL_NO_ERROR);
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    ASSUMPTION(glGetError() == GL_NO_ERROR);

    int viewLoc = glGetUniformLocation(myShader.getID(), "view");
    ASSUMPTION(glGetError() == GL_NO_ERROR);
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
    ASSUMPTION(glGetError() == GL_NO_ERROR);

    int projectionLoc = glGetUniformLocation(myShader.getID(), "projection");
    ASSUMPTION(glGetError() == GL_NO_ERROR);
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}

void draw_objects(std::vector<shader_ptr> &myShaders, 
                  std::vector<object_ptr> &objects,std::vector<frame_ptr> &obj_frames,
                  glm::mat4 &view, glm::mat4 &projection)
{
    Frame lightPos(glm::vec3(1.2f, 2.0f, 2.0f));
    for (std::size_t i = 0; i < objects.size(); ++i)
    {
        std::size_t shader_idx;
        if (objects[i]->is_lit())
        {
            myShaders[0]->use();
            myShaders[0]->setVec3("lightColor", glm::vec3(1.0f, 1.0f, 1.0f));
            myShaders[0]->setVec3("lightPos", lightPos.getPosition());
            shader_idx = 0;
        }
        else
        {
            myShaders[1]->use();
            shader_idx = 1;
        }
        myShaders[shader_idx]->setVec3("objectColor", objects[i]->getColor());
        
        
        glm::mat4 model = obj_frames[i]->getModelMat();

        send_matrices_to_shader(*myShaders[shader_idx], model, view, projection);

        objects[i]->getVAO().Bind();
        //glDrawArrays(GL_TRIANGLES, 0, 3);
        glDrawElements(GL_TRIANGLES, 
                    static_cast<GLsizei>(objects[i]->getIndices().size()), 
                    GL_UNSIGNED_INT, 
                    0);
        ASSUMPTION(glGetError() == GL_NO_ERROR);
    }
}

void draw_grid(std::vector<shader_ptr> &myShaders, Object &grid, Frame &grid_frame,
               glm::mat4 &view, glm::mat4 &projection)
{
    myShaders[1]->use();
    myShaders[1]->setVec3("objectColor", glm::vec3(0.5f, 0.5f, 0.5f));
    glm::mat4 grid_model = grid_frame.getModelMat() * grid_frame.getRotationMat();

    send_matrices_to_shader(*myShaders[0], grid_model, view, projection);

    grid.getVAO().Bind();
    glDrawElements(GL_LINES, 
                   static_cast<GLsizei>(grid.getIndices().size()),
                   GL_UNSIGNED_INT,
                   0);
    ASSUMPTION(glGetError() == GL_NO_ERROR);   
}

void gfx_draw(std::vector<shader_ptr> &myShaders, 
              Camera &camera, std::vector<object_ptr> &objects, 
              Frame &cam_frame, std::vector<frame_ptr> &obj_frames, 
              CameraController &cam_control, std::vector<obj_control_ptr> &obj_controls,
              Object &grid, Frame &grid_frame)
{
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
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

    glm::mat4 view;
    view = glm::lookAt(cam_frame.getPosition(), cam_frame.getPosition() + cam_control.getFrontVec(), cam_control.getUpVec());

    glm::mat4 projection;
    projection = glm::perspective(glm::radians(camera.getFOV()), 
                                  camera.getWindowSize().x / camera.getWindowSize().y, 
                                  0.1f, 
                                  100.0f);

    glEnable(GL_DEPTH_TEST);
    ASSUMPTION(glGetError() == GL_NO_ERROR);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    ASSUMPTION(glGetError() == GL_NO_ERROR);

    // DRAW OBJECTS
    // TO DO: Make it nicer
    draw_objects(myShaders, objects, obj_frames, view, projection);
    
    // DRAW GRID
    draw_grid(myShaders, grid, grid_frame, view, projection);

    //object.getVAO().Unbind();
}
