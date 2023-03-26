#include <studio/simulator.hpp>
#include <osi/opengl.hpp>
#include <osi/gui.hpp>
#include <utils/assumptions.hpp>

#include <gfx/vao.hpp>
#include <gfx/vbo.hpp>
#include <gfx/ebo.hpp>
#include <gfx/render.hpp> // Order important for compile
#include <gfx/shader.hpp>
#include <iostream>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
//#include <SDL2/sdl.h>
#include <SDL2/SDL.h>

void get_vertices(float const*& vertices, unsigned int &size)
{
    // TRIANGLE
    static const float traingle[] = {
        -0.5f, -0.5f, 0.0f, // left
         0.5f, -0.5f, 0.0f, // right
         0.0f,  0.5f, 0.0f  // top
    };

    // RECTANGLE
    static const float rectangle[] = {
    0.5f, 0.5f, 0.0f, // top right
    0.5f, -0.5f, 0.0f, // bottom right
    -0.5f, -0.5f, 0.0f, // bottom left
    -0.5f, 0.5f, 0.0f // top left
    };
    

    // CUBE
    static const float cube[] =
    {
        // positions      // texture coords

        //front
        0.2f, 0.2f, 0.0f,   // top right
        0.2f, -0.2f, 0.0f,   // bottom right
        -0.2f, -0.2f, 0.0f,  // bottom left
        -0.2f, 0.2f, 0.0f,  // top left

        //back
        0.2f, 0.2f, -0.4f,   // top right
        0.2f, -0.2f, -0.4f,  // bottom right
        -0.2f, -0.2f, -0.4f,  // bottom left
        -0.2f, 0.2f, -0.4f  // top left
    };
    vertices = cube;
    size = sizeof(vertices);
}

void get_indices(unsigned int const*& indices, unsigned int &size)
{
    static const unsigned int triangle[] = { // note that we start from 0!
    0, 1, 3, // first triangle
    1, 2, 3 // second triangle
    };

    static const unsigned int cube[] =
    {
       // front
       0, 1, 3,
       1, 2, 3,
       // back
       4, 5, 7,
       5, 6, 7,
       // right
       0, 1, 4,
       1, 4, 5,
       // left
       2, 3, 7,
       2, 6, 7,
       // top
       0, 3, 4,
       3, 4, 7,
       // bottom
       1, 2, 5,
       2, 5, 6
    };
    indices = cube;
    size = sizeof(indices);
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

void gfx_draw(Shader &myShader, VAO &VAO, Camera camera)
{
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    ASSUMPTION(glGetError() == GL_NO_ERROR);

    myShader.use();

    // glm::mat4 transform = glm::mat4(1.0f);
    // transform = glm::rotate(transform, glm::radians(90.0f), glm::vec3(0.0, 0.0, 1.0));
    // transform = glm::scale(transform, glm::vec3(0.5, 0.5, 0.5));
    // unsigned int transformLoc = glGetUniformLocation(myShader.ID, "transform");
    // glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(transform));

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::rotate(model, glm::radians(-55.0f), glm::vec3(1.0f, 0.0f, 0.0f));
    //model = glm::rotate(model, ((float)SDL_GetTicks() / 1000) * glm::radians(50.0f), glm::vec3(0.5f, 1.0f, 0.0f));

    // //     glm::mat4 view = glm::mat4(1.0f);
    // // note that we’re translating the scene in the reverse direction
    // //     view = glm::translate(view, glm::vec3(0.0f, 0.0f, -3.0f));

    glm::mat4 view;
    // view = glm::lookAt(glm::vec3(0.0f, 0.0f, 3.0f),
    //                    glm::vec3(0.0f, 0.0f, 0.0f),
    //                    glm::vec3(0.0f, 1.0f, 0.0f));

    view = glm::lookAt(camera.getPosVec(), camera.getPosVec() + camera.getFrontVec(), camera.getUpVec());

    glm::mat4 projection;
    //projection = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);
    projection = glm::perspective(glm::radians(camera.getFOV()), 
                                  camera.getWindowSize().x / camera.getWindowSize().y, 
                                  0.1f, 
                                  100.0f);

    send_matrices_to_shader(myShader, model, view, projection);

    glEnable(GL_DEPTH_TEST);
    ASSUMPTION(glGetError() == GL_NO_ERROR);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    ASSUMPTION(glGetError() == GL_NO_ERROR); // !!!!!!!!!!!!!!!!!!!!!!!

    VAO.Bind();
    //glDrawArrays(GL_TRIANGLES, 0, 3);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
    //glBindVertexArray(0);
}
