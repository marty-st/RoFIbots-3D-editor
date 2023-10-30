#ifndef LIGHT_INCLUDED
#define LIGHT_INCLUDED

#include <common/frame.hpp>
#include <common/node.hpp>
#include <common/objectbase.hpp>

#include <utils/math.hpp>

using frame_ptr = std::shared_ptr<Frame>;
using frame_weak_ptr = std::weak_ptr<Frame>;

class Light : public ObjectBase
{
protected:
    glm::vec3 color;
    frame_weak_ptr frame;
    bool is_point;
    
public:
    Light(glm::vec3 _color, frame_ptr _frame, bool _is_point = true) : color{_color}, frame{_frame}, is_point{_is_point} {}
    glm::vec3 getColor() const { return color; }

    virtual glm::vec4 getPosition() const
    { 
        frame_ptr f = frame.lock();
        return glm::vec4(f->getPosition(), static_cast<float>(is_point));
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