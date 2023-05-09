#ifndef CAMERA_INCLUDED
#define CAMERA_INCLUDED

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <gfx/objectbase.hpp>

class Camera : public ObjectBase
{
    float FOV = 45.0f;

    glm::u32vec2 window_size = glm::u32vec2{0, 0};

    public:
    Camera(float fov);

    float getFOV() const;
    void setFOV(float fov);

    glm::vec2 getWindowSize() const;
    void setWindowSize(glm::u32vec2 size);
};

#endif