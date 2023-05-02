#ifndef LIGHT_INCLUDED
#define LIGHT_INCLUDED

#include <glad/glad.h>
#include <glm/glm.hpp>

class Light
{
    glm::vec3* position;
    glm::vec3* color;
    Light(glm::vec3* _position, glm::vec3* _color) : position{_position}, color{_color} {}

    glm::vec3 getPosition() { return *position; }
    glm::vec3 getColor() { return *color; }
};

#endif