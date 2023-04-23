#include <gfx/cam_control.hpp>

void CameraController::setPitch(float yoffset)
{
    pitch += yoffset;

    if(pitch > 89.0f)
    {
        pitch = 89.0f;
    }
    if(pitch < -89.0f)
    {
        pitch = -89.0f;
    }
}

void CameraController::setYaw(float xoffset) { yaw += xoffset; }

void CameraController::setFrontVec()
{
    glm::vec3 front;
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    // front.x = glm::degrees(acos(cos(glm::radians(yaw)) * cos(glm::radians(pitch))));
    // front.y = glm::degrees(asin(sin(glm::radians(pitch))));
    // front.z = glm::degrees(sin(glm::radians(yaw)) * cos(glm::radians(pitch)));
    front = glm::normalize(front);
    glm::quat front_quat = glm::quatLookAt(front, getUpVec());
    bound_frame.setRotationQuat(front_quat);
}

void CameraController::turn(float xoffset, float yoffset)
{
    setYaw(xoffset);
    setPitch(yoffset);
    setFrontVec();
}

void CameraController::setSens(float x_size, float y_size)
{
    sens.x = sens_multiplier * x_size;
    sens.y = sens_multiplier * y_size;
}
