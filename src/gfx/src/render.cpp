#include <studio/simulator.hpp>
#include <osi/opengl.hpp>
#include <osi/gui.hpp>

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

Shader create_shader_program()
{
    Shader myShader("./data/shaders/basicshader.vert",
                    "./data/shaders/basicshader.frag");
    return myShader;
}

void get_vertices(float*& vertices, unsigned int &size)
{
    // TRIANGLE
    float traingle[] = {
        -0.5f, -0.5f, 0.0f, // left
         0.5f, -0.5f, 0.0f, // right
         0.0f,  0.5f, 0.0f  // top
    };

    // RECTANGLE
    float rectangle[] = {
    0.5f, 0.5f, 0.0f, // top right
    0.5f, -0.5f, 0.0f, // bottom right
    -0.5f, -0.5f, 0.0f, // bottom left
    -0.5f, 0.5f, 0.0f // top left
    };
    

    // CUBE
    float cube[] =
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

void get_indices(unsigned int*& indices, unsigned int &size)
{
    unsigned int triangle[] = { // note that we start from 0!
    0, 1, 3, // first triangle
    1, 2, 3 // second triangle
    };

    unsigned int cube[] =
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

bool create_buffer(unsigned int &VAO, unsigned int &VBO, unsigned int &EBO)
{
    // set up vertex data (and buffer(s)) and configure vertex attributes
    // ------------------------------------------------------------------
    /** VERTEX INPUT **/

    // TRIANGLE
    float vertices_traingle[] = {
        -0.5f, -0.5f, 0.0f, // left
         0.5f, -0.5f, 0.0f, // right
         0.0f,  0.5f, 0.0f  // top
    };

    // RECTANGLE
    float vertices[] = {
    0.5f, 0.5f, 0.0f, // top right
    0.5f, -0.5f, 0.0f, // bottom right
    -0.5f, -0.5f, 0.0f, // bottom left
    -0.5f, 0.5f, 0.0f // top left
    };
    unsigned int indices[] = { // note that we start from 0!
    0, 1, 3, // first triangle
    1, 2, 3 // second triangle
    };

    // CUBE
    float vertices_cube[] =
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

    unsigned int indices_cube[] =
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

    /* Order of upcoming buffer creation and binding is important. */
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
    // bind the Vertex Array Object first, then bind and set vertex buffer(s), and then configure vertex attributes(s).
    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices_cube), vertices_cube, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices_cube), indices_cube, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // note that this is allowed, the call to glVertexAttribPointer registered VBO as the vertex attribute's bound vertex buffer object so afterwards we can safely unbind
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    // You can unbind the VAO afterwards so other VAO calls won't accidentally modify this VAO, but this rarely happens. Modifying other
    // VAOs requires a call to glBindVertexArray anyways so we generally don't unbind VAOs (nor VBOs) when it's not directly necessary.
    glBindVertexArray(0); // IS THIS REQUIRED?
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    return true;
}

void send_matrices_to_shader(Shader &myShader, glm::mat4 &model, glm::mat4 &view, glm::mat4 &projection)
{
    int modelLoc = glGetUniformLocation(myShader.getID(), "model");
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

    int viewLoc = glGetUniformLocation(myShader.getID(), "view");
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

    int projectionLoc = glGetUniformLocation(myShader.getID(), "projection");
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
}

// GLOBAL VARIABLES
glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 3.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

float pitch;
float yaw = -90.0f;
int prev_mouse_x;
int prev_mouse_y;
const Uint8* keyboard;

void process_input()
{
    SDL_PumpEvents();
    keyboard = SDL_GetKeyboardState(NULL);

    const float cameraSpeed = 0.05f; // adjust accordingly
    if (keyboard[SDL_SCANCODE_W])
        cameraPos += cameraSpeed * cameraFront;
    if (keyboard[SDL_SCANCODE_S])
        cameraPos -= cameraSpeed * cameraFront;
    if (keyboard[SDL_SCANCODE_A])
        cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    if (keyboard[SDL_SCANCODE_D])
        cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    if (keyboard[SDL_SCANCODE_R])
        cameraPos += cameraSpeed * cameraUp;
    if (keyboard[SDL_SCANCODE_F])
        cameraPos -= cameraSpeed * cameraUp;
}

void process_mouse()
{
    //SDL_SetWindowGrab(window, SDL_TRUE); -- currently possible in run.cpp
    SDL_PumpEvents();
    SDL_Event event;
    SDL_PollEvent(&event);

    int curr_mouse_x;
    int curr_mouse_y;

    unsigned int mouse = SDL_GetMouseState(&curr_mouse_x, &curr_mouse_y);

    if (!(mouse & SDL_BUTTON_LMASK))
    {
        prev_mouse_x = curr_mouse_x;
        prev_mouse_y = curr_mouse_y;
        return;
    }

    float xoffset = static_cast<float>(curr_mouse_x - prev_mouse_x);
    float yoffset = static_cast<float>(prev_mouse_y - curr_mouse_y);

    prev_mouse_x = curr_mouse_x;
    prev_mouse_y = curr_mouse_y;

    const float sensitivity = 0.1f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;

    if(pitch > 89.0f)
    {
        pitch = 89.0f;
    }
    if(pitch < -89.0f)
    {
        pitch = -89.0f;
    }

    glm::vec3 front;
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraFront = glm::normalize(front);
}

void gfx_draw(Shader &myShader, VAO &myVAO)
{
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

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

    process_input();
    process_mouse();

    view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);

    glm::mat4 projection;
    projection = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);

    send_matrices_to_shader(myShader, model, view, projection);

    glEnable(GL_DEPTH_TEST);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    int fill_mode = keyboard[SDL_SCANCODE_X] ? GL_FILL : GL_LINE;
    glPolygonMode(GL_FRONT_AND_BACK, fill_mode);
    
    myVAO.Bind();
    //glDrawArrays(GL_TRIANGLES, 0, 3);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
    //glBindVertexArray(0);
}
