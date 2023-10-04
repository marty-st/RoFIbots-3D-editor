#ifndef CAMERA_INCLUDED
#define CAMERA_INCLUDED

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <memory>

#include <common/objectbase.hpp>
#include <common/frame.hpp>

using frame_ptr = std::shared_ptr<Frame>;
using frame_weak_ptr = std::weak_ptr<Frame>;

class Camera : public ObjectBase
{
    float FOV = 45.0f;
    glm::u32vec2 window_size = glm::u32vec2{0, 0};

    frame_weak_ptr frame;

public:
    Camera(float _FOV, frame_weak_ptr _frame);

    float getFOV() const;
    void setFOV(float _FOV);

    glm::vec2 getWindowSize() const;
    void setWindowSize(glm::u32vec2 _window_size);

    frame_ptr getFrame() const
    {
        frame_ptr f = frame.lock();
        return f;
    }
};

#endif