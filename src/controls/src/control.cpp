#include <controls/control.hpp>

void Controller::setStep(float dt)
{
    step = speed * dt;
}
void Controller::setSpeed(float _speed)
{
    speed = _speed;
}

void Controller::setup(float dt, frame_ptr frame)
{
    setFrame(frame);
    setStep(dt);
}

void Controller::keyboardMove(const std::unordered_set<std::string> &held_keys, 
                              const std::unordered_set<std::string> &pressed_keys)
{
    if (held_keys.contains("W"))
        forward();
    if (held_keys.contains("S"))
        backward();
    if (held_keys.contains("A"))
        left();
    if (held_keys.contains("D"))
        right();
    if (held_keys.contains("R"))
        up();
    if (held_keys.contains("F"))
        down();

    if (pressed_keys.contains("P"))
        stepForward(1.0f);
    if (pressed_keys.contains("O"))
        stepBackward(1.0f);    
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

void Controller::stepForward(float step_size)
{
    bound_frame->translatePosVec(step_size * getFrontVec());
}
void Controller::stepBackward(float step_size)
{
    bound_frame->translatePosVec(-step_size * getFrontVec());
}