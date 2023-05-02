#ifndef CAM_CONTROL_INCLUDED
#define CAM_CONTROL_INCLUDED

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <gfx/control.hpp>

#include <osi/window.hpp>
#include <osi/keyboard.hpp>
#include <osi/mouse.hpp>

class CameraController : public Controller
{
    float overall_pitch = 0.0f;
    float overall_yaw = -90.0f; 

    glm::vec2 sens;
    float sens_multiplier = 10.0f;

public:
    using Controller::Controller;

    float getPitch() { return overall_pitch; }
    float getYaw() { return overall_yaw; }
    void adjustPitch(float yoffset);
    void setYaw(float xoffset);

    void setFrontVec(float xoffset, float yoffset);

    void turn(float xoffset, float yoffset);

    glm::vec2 getSens() { return sens; }
    void setSens(float x_size, float y_size);
    void setSensMultiplier(float multiplier) { sens_multiplier = multiplier; }

    void process_mouse(const osi::Mouse &mouse, const osi::Window &window, bool &editor_running);
};

#endif