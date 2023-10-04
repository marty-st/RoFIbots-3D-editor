#ifndef CONTROL_INCLUDED
#define CONTROL_INCLUDED

#include <common/frame.hpp>

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <memory>
#include <string>
#include <unordered_set>

using frame_ptr = std::shared_ptr<Frame>;

class Controller
{
protected:
    float speed = 2.5f;
    float step = 0;

    frame_ptr bound_frame;

public:
    Controller() = default;

    void setFrame(frame_ptr frame) { bound_frame = frame; }
    void setup(float dt, frame_ptr frame);

    virtual glm::vec3 getFrontVec() const { return -bound_frame->getRotationAxisZ(); }
    virtual glm::vec3 getUpVec() const { return bound_frame->getRotationAxisY(); }
    // virtual void setUpVec();

    void setStep(float dt);
    float getSpeed() const { return speed; }
    void setSpeed(float _speed);

    void teleport(glm::vec3 new_position) { bound_frame->setPosVec(new_position); }

    void keyboardMove(const std::unordered_set<std::string> &pressed_keys);
    void forward();
    void backward();
    void left();
    void right();
    void up();
    void down();
    void rotate(glm::vec3 rotational_difference);
};

#endif