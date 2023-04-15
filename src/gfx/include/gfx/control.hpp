#ifndef CONTROL_INCLUDED
#define CONTROL_INCLUDED

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <gfx/frame.hpp>
#include <unordered_set>
#include <string>

class Controller
{
protected:
    //zrusit, pouzivat frame, camera tez
    glm::vec3 frontVec = glm::vec3(0.0f, 0.0f, -1.0f); 
    glm::vec3 upVec = glm::vec3(0.0f, 1.0f, 0.0f);


    float speed = 2.5f;
    float step = 0;

    //shared ptr
    Frame &bound_frame;

public:
    Controller(Frame &frame) 
    : bound_frame{frame} {}

    // glm::vec3 getFrontVec() { return frontVec; }
    // glm::vec3 getUpVec() { return upVec; }
    virtual glm::vec3 getFrontVec() { return frontVec; }
    virtual glm::vec3 getUpVec() { return upVec; }
    virtual void setFrontVec() = 0;
    //void setUpVec(); TO DO

    void setStep(float dt);
    void setSpeed(float new_speed);

    void teleport(glm::vec3 new_position) { bound_frame.setPosVec(new_position); }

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