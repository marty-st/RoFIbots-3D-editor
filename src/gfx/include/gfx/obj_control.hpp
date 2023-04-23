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
public:
    using Controller::Controller;
};


#endif