#ifndef CONTROL_INCLUDED
#define CONTROL_INCLUDED

#include <common/frame.hpp>
#include <utils/math.hpp>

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

    frame_ptr getFrame() { return bound_frame; }
    void setFrame(frame_ptr frame) { bound_frame = frame; }
    void setup(float dt, frame_ptr frame);

    virtual glm::vec3 getFrontVec() const { return -bound_frame->getRotationAxisZ(); }
    virtual glm::vec3 getUpVec() const { return bound_frame->getRotationAxisY(); }
    // virtual void setUpVec();

    void setStep(float dt);
    float getSpeed() const { return speed; }
    void setSpeed(float _speed);

    void teleport(glm::vec3 new_position) { bound_frame->setPosVec(new_position); }
    void setRotation(glm::vec3 rotation) { bound_frame->setRotationQuat(rotation); }
    void setRotation(glm::quat rotation) { bound_frame->setRotationQuat(rotation); }

    void setPos(glm::vec3 position) { bound_frame->setPosVec(position); }
    void setPos(float x, float y, float z) { bound_frame->setPosVec(glm::vec3(x, y, z)); }
    void setPosX(float coord) { bound_frame->setPosVec(glm::vec3(coord, bound_frame->getPosition().y, bound_frame->getPosition().z)); }
    void setPosY(float coord) { bound_frame->setPosVec(glm::vec3(bound_frame->getPosition().x, coord, bound_frame->getPosition().z)); }
    void setPosZ(float coord) { bound_frame->setPosVec(glm::vec3(bound_frame->getPosition().x, bound_frame->getPosition().y, coord)); }

    void translate(glm::vec3 direction) { bound_frame->translatePosVec(direction); }

    virtual void keyboardMove(const std::unordered_set<std::string> &held_keys, 
                              const std::unordered_set<std::string> &pressed_keys);
    void forward();
    void backward();
    void left();
    void right();
    void up();
    void down();
    void rotate(glm::vec3 rotational_difference);

    void stepForward(float step_size);
    void stepBackward(float step_size);
};

#endif