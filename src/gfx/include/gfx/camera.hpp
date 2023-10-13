#ifndef CAMERA_INCLUDED
#define CAMERA_INCLUDED

#include <common/frame.hpp>
#include <common/objectbase.hpp>
#include <utils/math.hpp>

#include <memory>

using frame_ptr = std::shared_ptr<Frame>;
using frame_weak_ptr = std::weak_ptr<Frame>;

class Camera : public ObjectBase
{
    float FOV = 45.0f;
    glm::u32vec2 window_size = glm::u32vec2{0, 0};
    bool is_perspective = true;

    frame_weak_ptr frame;

public:
    Camera(float _FOV, frame_weak_ptr _frame);

    float getFOV() const;
    void setFOV(float _FOV);

    glm::vec2 getWindowSize() const;
    void setWindowSize(glm::u32vec2 _window_size);

    bool isPerspective() const { return is_perspective; }
    void setPerspective(bool _is_perspective) { is_perspective = _is_perspective; }

    frame_ptr getFrame() const
    {
        frame_ptr f = frame.lock();
        return f;
    }
};

#endif