#ifndef CAMERA_INCLUDED
#define CAMERA_INCLUDED

#include<glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Camera
{
    glm::vec3 posVec = glm::vec3(0.0f, 0.0f, 3.0f);
    glm::vec3 frontVec = glm::vec3(0.0f, 0.0f, -1.0f);
    glm::vec3 upVec = glm::vec3(0.0f, 1.0f, 0.0f);

    const float speed = 0.05f; //TO DO: change

    float pitch = 0.0f;
    float yaw = -90.0f;

    public:
    void forward();
    void backward();
    void left();
    void right();
    void up();
    void down();

    float getPitch();
    float getYaw();
    void setPitch(float yoffset);
    void setYaw(float xoffset);

    glm::vec3 getFrontVec();
    glm::vec3 getPosVec();
    glm::vec3 getUpVec();
    void setFrontVec();
    //void setPosVec();
    //void setUpVec();
};

#endif