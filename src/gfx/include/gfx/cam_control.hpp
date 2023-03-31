#ifndef CAM_CONTROL_INCLUDED
#define CAM_CONTROL_INCLUDED

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <gfx/control.hpp>

class CameraController : public Controller
{
    // TO DO: change to use quaternion
    float pitch = 0.0f;
    float yaw = -90.0f; 

    glm::vec2 sens;
    float sens_multiplier = 400.0f;

public:
    using Controller::Controller;

    float getPitch() { return pitch; }
    float getYaw() { return yaw; }
    void setPitch(float yoffset);
    void setYaw(float xoffset);

    void setFrontVec() override;

    void turn(float xoffset, float yoffset);

    glm::vec2 getSens() { return sens; }
    void setSens(float x_size, float y_size);
    void setSensMultiplier(float multiplier) { sens_multiplier = multiplier; }
    
};

#endif