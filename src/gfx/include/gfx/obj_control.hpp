#ifndef OBJ_CONTROL_INCLUDED
#define OBJ_CONTROL_INCLUDED

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <gfx/control.hpp>
#include <gfx/frame.hpp>
#include <unordered_set>
#include <string>

class ObjectController : public Controller
{
    // QUESTION: set automatically relative to camera or axis movement?
    // Currently: axis
    // glm::vec3 frontVec = glm::vec3(0.0f, 0.0f, -1.0f); 
    // glm::vec3 upVec = glm::vec3(0.0f, 1.0f, 0.0f);

public:
    using Controller::Controller;
    void setFrontVec() override;

    //void rotate() TO DO
};


#endif