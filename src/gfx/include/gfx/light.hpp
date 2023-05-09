#ifndef LIGHT_INCLUDED
#define LIGHT_INCLUDED

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <gfx/frame.hpp>
#include <gfx/objectbase.hpp>

class Light : public ObjectBase
{
protected:
    glm::vec3 color;
    Frame frame;
public:
    Light(glm::vec3 _color, glm::vec3 _pos) : color{_color}, frame{_pos} {}
    glm::vec3 getColor() { return color; }

    virtual glm::vec3 getPosition() const { return frame.getPosition(); }
    virtual glm::vec3 getDirection() const { return frame.getPosition(); }
    virtual ~Light() = default;
};

class DirLight : public Light
{
public:
    using Light::Light;
};

class PointLight : public Light
{
public:
    using Light::Light;
};

#endif