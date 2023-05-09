#ifndef CONTROL_INCLUDED
#define CONTROL_INCLUDED

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <gfx/frame.hpp>
#include <unordered_set>
#include <string>
#include <memory>

//#include <studio/simulator.hpp>

class Controller
{
protected:
    float speed = 2.5f;
    float step = 0;

    // FTO DO: shared ptr
    // Frame* bound_frame;
    std::shared_ptr<Frame> bound_frame;

public:
    // Controller(Frame* frame) 
    // : bound_frame{frame} {}
    Controller() = default;

    void setFrame(std::shared_ptr<Frame> frame) { bound_frame = frame; }
    // void setFrame(Frame* frame) { bound_frame = frame; }

    virtual glm::vec3 getFrontVec() const { return -bound_frame->getRotationAxisZ(); }
    virtual glm::vec3 getUpVec() const { return glm::vec3(0.0f, 1.0f, 0.0f); }
    // virtual void setUpVec();

    void setStep(float dt);
    void setSpeed(float new_speed);

    void teleport(glm::vec3 new_position) { bound_frame->setPosVec(new_position); }

    void move(const std::unordered_set<std::string> &pressed_keys);
    void forward();
    void backward();
    void left();
    void right();
    void up();
    void down();
    void rotate(glm::vec3 rotational_difference);
};

#endif