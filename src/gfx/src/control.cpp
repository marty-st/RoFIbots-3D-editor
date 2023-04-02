#include <gfx/control.hpp>

void Controller::setStep(float dt)
{
    step = speed * dt;
}
void Controller::setSpeed(float new_speed)
{
    speed = new_speed;
}

void Controller::move(const std::unordered_set<std::string> &pressed_keys)
{
    if (pressed_keys.contains("W"))
        forward();
    if (pressed_keys.contains("S"))
        backward();
    if (pressed_keys.contains("A"))
        left();
    if (pressed_keys.contains("D"))
        right();
    if (pressed_keys.contains("R"))
        up();
    if (pressed_keys.contains("F"))
        down();
}

void Controller::forward()
{
    bound_frame.setPositionVec(bound_frame.getPosition() + step * frontVec);
}
void Controller::backward()
{
    bound_frame.setPositionVec(bound_frame.getPosition() - step * frontVec);
}
void Controller::left()
{
    bound_frame.setPositionVec(bound_frame.getPosition() - step * glm::normalize(glm::cross(frontVec, upVec)));
}
void Controller::right()
{
    bound_frame.setPositionVec(bound_frame.getPosition() + step * glm::normalize(glm::cross(frontVec, upVec)));
}
void Controller::up()
{
    bound_frame.setPositionVec(bound_frame.getPosition() + step * upVec);
}
void Controller::down()
{
    bound_frame.setPositionVec(bound_frame.getPosition() - step * upVec);
}

void Controller::rotate(glm::vec3 rotational_difference)
{
    bound_frame.setrotationQuat(rotational_difference);
}