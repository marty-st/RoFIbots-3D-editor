#include <gfx/camera.hpp>

Camera::Camera(float _FOV, frame_weak_ptr _frame) : FOV{_FOV}, frame{_frame} {}


float Camera::getFOV() const { return FOV; }
void Camera::setFOV(float fov) { FOV = fov <= 120 ? fov : 120; }

glm::vec2 Camera::getWindowSize() const
{
    return window_size;
}

void Camera::setWindowSize(glm::u32vec2 size)
{
    window_size = size;
}