#ifndef LIGHT_INCLUDED
#define LIGHT_INCLUDED

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <common/frame.hpp>
#include <common/node.hpp>
#include <common/objectbase.hpp>

using frame_ptr = std::shared_ptr<Frame>;
using frame_weak_ptr = std::weak_ptr<Frame>;

class Light : public ObjectBase
{
protected:
    glm::vec3 color;
    frame_weak_ptr frame;
    
public:
    Light(glm::vec3 _color, frame_ptr _frame) : color{_color}, frame{_frame} {}
    glm::vec3 getColor() const { return color; }

    virtual glm::vec3 getPosition() const
    { 
        frame_ptr f = frame.lock();
        return f->getPosition();
    }
    virtual glm::vec3 getDirection() const { return getPosition(); }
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