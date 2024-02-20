#ifndef LIGHT_INCLUDED
#define LIGHT_INCLUDED

#include <common/frame.hpp>
#include <common/node.hpp>
#include <common/objectbase.hpp>

#include <utils/math.hpp>

class Light : public ObjectBase
{
protected:
    // glm::vec3 color;
    frame_weak_ptr frame;
    bool is_point;

    glm::vec4 ambient_color;
    glm::vec4 diffuse_color;
    glm::vec4 specular_color;
    glm::vec4 cone_direction;
    
public:
    /* LEGACY CONSTRUCTOR */
    Light(glm::vec3 _color, frame_ptr _frame, bool _is_point = true) 
    : ambient_color{glm::vec4(_color, 0.0f)}, diffuse_color{glm::vec4(_color, 0.0f)}, specular_color{glm::vec4(_color, 0.0f)}, cone_direction{glm::vec4(0.0f)}, 
      frame{_frame}, is_point{_is_point} {}
    /*--------------------*/

    Light(frame_ptr _frame, glm::vec4 _ambient_color, glm::vec4 _diffuse_color, glm::vec4 _specular_color, bool _is_point = true)
    : frame{_frame}, is_point{_is_point}, ambient_color{_ambient_color}, diffuse_color{_diffuse_color}, specular_color{_specular_color} {}

    Light(frame_ptr _frame, glm::vec4 _ambient_color, glm::vec4 _diffuse_color, glm::vec4 _specular_color, glm::vec3 _cone_direction)
    : frame{_frame}, ambient_color{_ambient_color}, diffuse_color{_diffuse_color}, specular_color{_specular_color}, cone_direction{glm::vec4(_cone_direction, 0.0f)} 
    {
        is_point = true;
    }

    virtual glm::vec4 getPosition() const
    { 
        frame_ptr f = frame.lock();
        return glm::vec4(f->getPositionWorld(), static_cast<float>(is_point));
    }

    const glm::vec4 &getAmbientColor() const { return ambient_color; }
    const glm::vec4 &getDiffuseColor() const { return diffuse_color; }
    const glm::vec4 &getSpecularColor() const { return specular_color; }
    const glm::vec4 &getConeDirection() const { return cone_direction; }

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