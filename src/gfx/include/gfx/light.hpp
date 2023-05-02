#ifndef LIGHT_INCLUDED
#define LIGHT_INCLUDED

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <gfx/frame.hpp>

class Light
{
protected:
    glm::vec3 color;
public:
    Light(glm::vec3 _color) : color{_color} {}
    glm::vec3 getColor() { return color; }

    // WTF, FIX!!!
    virtual glm::vec3 getPosition() { return color; }
    virtual ~Light() = default;
};

class DirLight : public Light
{
    glm::vec3 direction;
public:
    using Light::Light;
    DirLight(glm::vec3 _color, glm::vec3 _direction) : Light{_color}, direction{_direction} {}
    glm::vec3 getDirection() { return direction; }
};

class PointLight : public Light
{
    glm::vec3 position;
    bool bound_to_frame = false;
    std::shared_ptr<Frame> bound_frame;

public:
    using Light::Light;
    PointLight(glm::vec3 _color, glm::vec3 _position) : Light{_color}, position{_position} {}
    PointLight(glm::vec3 _color, std::shared_ptr<Frame> _bound_frame) 
    : Light{_color}, bound_frame{_bound_frame} { bound_to_frame = true; }

    glm::vec3 getPosition() override { return bound_to_frame ? bound_frame->getPosition() : position; }
};

#endif