#ifndef CAMERA_INCLUDED
#define CAMERA_INCLUDED

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Camera
{
    glm::vec3 posVec = glm::vec3(0.0f, 0.0f, 3.0f);
    glm::vec3 frontVec = glm::vec3(0.0f, 0.0f, -1.0f);
    glm::vec3 upVec = glm::vec3(0.0f, 1.0f, 0.0f);

    float FOV = 45.0f;

    float speed = 2.5f;
    float step = 0;

    glm::vec2 sens;
    float sens_multiplier = 400.0f;

    float pitch = 0.0f;
    float yaw = -90.0f;

    glm::u32vec2 window_size = glm::u32vec2{0, 0};

    public:
    Camera(glm::vec3 const& pos, glm::vec3 const& direction, float fov);

    void forward();
    void backward();
    void left();
    void right();
    void up();
    void down();

    float getFOV();
    void setFOV(float fov);

    float getPitch();
    float getYaw();
    void setPitch(float yoffset);
    void setYaw(float xoffset);

    glm::vec3 getFrontVec();
    glm::vec3 getPosVec();
    glm::vec3 getUpVec();
    void setFrontVec();
    //void setPosVec(); TO DO
    //void setUpVec(); TO DO

    void turn(float xoffset, float yoffset);

    void setSpeed(float dt);
    void setSpeedMultiplier(float multiplier);

    glm::vec2 getSens();
    void setSens(float x_size, float y_size);
    void setSensMultiplier(float multiplier);

    glm::vec2 getWindowSize();
    void setWindowSize(glm::u32vec2 size);
};

#endif