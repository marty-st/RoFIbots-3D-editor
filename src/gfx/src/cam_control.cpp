#include <gfx/cam_control.hpp>
#include <iostream>

void CameraController::setFrontVec(float xoffset, float yoffset)
{
    // TO DO: fix pitch
    auto pitch = glm::angleAxis(yoffset, glm::vec3(1, 0, 0));
    auto yaw = glm::angleAxis(-xoffset, glm::vec3(0, 1, 0));
    auto temp_rot_quat = pitch * bound_frame->getRotation();
    auto temp_y_axis = glm::column(glm::toMat3(temp_rot_quat), 1);
    std::cout << "dot product: " << glm::dot(temp_y_axis, glm::vec3(0, 1, 0)) << std::endl;
    if (glm::dot(temp_y_axis, glm::vec3(0, 1, 0)) > 0.15f) // 0
    {
        bound_frame->rotateRotationQuat(pitch * yaw);
    }
}

void CameraController::turn(float xoffset, float yoffset)
{
    if (xoffset == 0 && yoffset == 0)
        return;

    setFrontVec(xoffset, yoffset);
}

void CameraController::setSens(float x_size, float y_size)
{
    sens.x = sens_multiplier * x_size;
    sens.y = sens_multiplier * y_size;
}


void CameraController::process_mouse(const osi::Mouse &mouse, const osi::Window &window, bool &editor_running)
{
    if (window.is_minimized())
        return;

    float xoffset = 0;
    float yoffset = 0;

    if (mouse.down().contains("MouseLeft")
        && window.is_mouse_in_window())
    {
        glm::i32vec2 offset = mouse.pos_delta();
        xoffset = static_cast<float>(offset.x);
        yoffset = static_cast<float>(-offset.y);

        if (!editor_running || (editor_running && window.is_resized()))
        {
            setSens(window.pixel_size_in_meters().x,
                                window.pixel_size_in_meters().y);
            editor_running = true;
        }
        xoffset *= getSens().x;
        yoffset *= getSens().y;
    }

    turn(xoffset, yoffset);
}