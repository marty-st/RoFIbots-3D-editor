#ifndef CAM_CONTROL_INCLUDED
#define CAM_CONTROL_INCLUDED

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <controls/control.hpp>

#include <osi/window.hpp>
#include <osi/keyboard.hpp>
#include <osi/mouse.hpp>

class CameraController : public Controller
{
    glm::vec2 sens;
    float sens_multiplier = 10.0f;

public:
    using Controller::Controller;

    void turn(float xoffset, float yoffset);

    glm::vec2 getSens() const { return sens; }
    void setSens(float x_size, float y_size);
    void setSensMultiplier(float _sens_multiplier) { sens_multiplier = _sens_multiplier; }

    void processMouse(const osi::Mouse &mouse, const osi::Window &window, bool &editor_running);
};

#endif