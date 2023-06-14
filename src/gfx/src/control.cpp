#include <gfx/control.hpp>

void Controller::setStep(float dt)
{
    step = speed * dt;
}
void Controller::setSpeed(float new_speed)
{
    speed = new_speed;
}

void Controller::setup(float dt, frame_ptr frame)
{
    setFrame(frame);
    setStep(dt);
}

void Controller::keyboard_move(const std::unordered_set<std::string> &pressed_keys)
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
    bound_frame->translatePosVec(step * getFrontVec());
}
void Controller::backward()
{
    bound_frame->translatePosVec(-step * getFrontVec());
}
void Controller::left()
{
    bound_frame->translatePosVec(-step * glm::normalize(glm::cross(getFrontVec(), getUpVec())));
}
void Controller::right()
{
    bound_frame->translatePosVec(step * glm::normalize(glm::cross(getFrontVec(), getUpVec())));
}
void Controller::up()
{
    bound_frame->translatePosVec(step * getUpVec());
}
void Controller::down()
{
    bound_frame->translatePosVec(-step * getUpVec());
}

void Controller::rotate(glm::vec3 rotational_difference)
{
    bound_frame->rotateRotationQuat(rotational_difference);
}
