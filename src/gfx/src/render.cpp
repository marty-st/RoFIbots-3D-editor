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

void gfx_draw(Shader &myShader, 
              Camera &camera, std::vector<Object> &objects, 
              Frame &cam_frame, std::vector<Frame> &obj_frames, 
              CameraController &cam_control, std::vector<ObjectController> &obj_controls)
{
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    ASSUMPTION(glGetError() == GL_NO_ERROR);

    Frame lightPos(glm::vec3(1.2f, 10.0f, 10.0f), glm::vec3(0.0f, 0.0f, 0.0f));

    myShader.use();
    myShader.setVec3("objectColor", glm::vec3(1.0f, 0.5f, 0.31f));
    myShader.setVec3("lightColor", glm::vec3(1.0f, 1.0f, 1.0f));
    myShader.setVec3("lightPos", lightPos.getPosition());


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
    view = glm::lookAt(cam_frame.getPosition(), 
                       cam_frame.getPosition() + cam_control.getFrontVec(), 
                       cam_control.getUpVec());

    glm::mat4 projection;
    projection = glm::perspective(glm::radians(camera.getFOV()), 
                                  camera.getWindowSize().x / camera.getWindowSize().y, 
                                  0.1f, 
                                  100.0f);

    for (std::size_t idx = 0; idx < objects.size(); ++idx)
    {
        glm::mat4 model = obj_frames[idx].getModelMat() * obj_frames[idx].getRotationMat();
        send_matrices_to_shader(myShader, model, view, projection);

        glEnable(GL_DEPTH_TEST);
        ASSUMPTION(glGetError() == GL_NO_ERROR);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        ASSUMPTION(glGetError() == GL_NO_ERROR);

        objects[idx].getVAO().Bind();
        //glDrawArrays(GL_TRIANGLES, 0, 3);
        glDrawElements(GL_TRIANGLES, 
                    static_cast<GLsizei>(objects[idx].getIndices().size()), 
                    GL_UNSIGNED_INT, 
                    0);
        ASSUMPTION(glGetError() == GL_NO_ERROR);
        // objects[idx].getVAO().Unbind();
        // ASSUMPTION(glGetError() == GL_NO_ERROR);
    }
    
}
