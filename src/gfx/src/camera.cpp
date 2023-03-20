#include <gfx/camera.hpp>

void Camera::forward()
{
    posVec += speed * frontVec;
}
void Camera::backward()
{
    posVec -= speed * frontVec;
}
void Camera::left()
{
    posVec -= glm::normalize(glm::cross(frontVec, upVec)) * speed;
}
void Camera::right()
{
    posVec += glm::normalize(glm::cross(frontVec, upVec)) * speed;
}
void Camera::up()
{
    posVec += speed * upVec;
}
void Camera::down()
{
    posVec -= speed * upVec;
}

float Camera::getPitch() { return pitch; }
float Camera::getYaw() { return yaw; }
void Camera::setPitch(float yoffset)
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

void Camera::setYaw(float xoffset) { yaw += xoffset; }

glm::vec3 Camera::getFrontVec() { return frontVec; }
glm::vec3 Camera::getPosVec() { return posVec; }
glm::vec3 Camera::getUpVec() { return upVec; }

void Camera::setFrontVec()
{
    glm::vec3 front;
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    frontVec = glm::normalize(front);
}

// void Camera::setPosVec()
// void Camera::setUpVec()

void Camera::setSpeed(float dt)
{
    speed = speed_multiplier * dt;
}
void Camera::setSpeedMultiplier(float multiplier)
{
    speed_multiplier = multiplier;
}

glm::vec2 Camera::getSens()
{
    return sens;
}

void Camera::setSens(float x_size, float y_size)
{
    sens.x = sens_multiplier * x_size;
    sens.y = sens_multiplier * y_size;
}

void Camera::setSensMultiplier(float multiplier)
{
    sens_multiplier = multiplier;
}

glm::vec2 Camera::getWindowSize()
{
    return window_size;
}

void Camera::setWindowSize(glm::u32vec2 size)
{
    window_size = size;
}