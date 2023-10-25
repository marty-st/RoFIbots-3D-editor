#include <controls/cam_control.hpp>

void CameraController::turn(float xoffset, float yoffset)
{
    if (xoffset == 0 && yoffset == 0)
        return;

    auto vertical_rot = glm::angleAxis(-yoffset, bound_frame->getRotationAxisX());
    auto horizontal_rot = glm::angleAxis(xoffset, glm::vec3(0.0f, 1.0f, 0.0f));

    auto R = glm::toMat3(glm::angleAxis(-yoffset, bound_frame->getRotationAxisX()));
    glm::vec3 rotated_y = glm::normalize(R * bound_frame->getRotationAxisY());
    
    auto dprod = glm::dot(rotated_y, glm::vec3(0.0f, 1.0f, 0.0f));

    if (dprod > 0.0f)
    {
        bound_frame->rotateRotationQuat(vertical_rot);
        bound_frame->rotateRotationQuat(horizontal_rot);
    }
}

void CameraController::setSens(float x_size, float y_size)
{
    sens.x = sens_multiplier * x_size;
    sens.y = sens_multiplier * y_size;
}


void CameraController::mouseMove(const osi::Mouse &mouse, const osi::Window &window, bool &editor_running)
{
    if (window.is_minimized())
        return;

    float xoffset = 0;
    float yoffset = 0;

    if (mouse.down().contains("MouseRight")
        && window.is_mouse_in_window())
    {
        glm::i32vec2 offset = mouse.pos_delta();
        xoffset = static_cast<float>(offset.x);
        yoffset = static_cast<float>(-offset.y);

        if (!editor_running || (editor_running && window.is_resized()))
        {
            setSens(window.pixel_size_in_meters().x,
                                window.pixel_size_in_meters().y);
            editor_running = true;
        }
        xoffset *= getSens().x;
        yoffset *= getSens().y;
    }

    turn(xoffset, yoffset);
}
void OrbitCameraController::keyboardMove(const std::unordered_set<std::string> &held_keys, const std::unordered_set<std::string> &pressed_keys)
{
    // these should also move the target
    if (held_keys.contains("W")) // redo
        forward();
    if (held_keys.contains("S")) // redo
        backward();
    if (held_keys.contains("A"))
        left();
    if (held_keys.contains("D"))
        right();
    if (held_keys.contains("R")) // redo
        up();
    if (held_keys.contains("F")) // redo
        down();

    // if (pressed_keys.contains("P"))
    //     stepForward(1.0f);
    // if (pressed_keys.contains("O"))
    //     stepBackward(1.0f);
}
void OrbitCameraController::mouseMove(const osi::Mouse &mouse, const osi::Window &window, bool &editor_running)
{
    if (window.is_minimized()
        || !window.is_mouse_in_window())
        return;
        
    if (mouse.just_pressed().contains("MouseWheelUp"))
        zoom = (zoom - 0.5f) < 1.0f ? 1.0f : zoom - 0.5f; 

    if (mouse.just_pressed().contains("MouseWheelDown"))
        zoom = (zoom + 0.5f) > 20.0f ? 20.0f : zoom + 0.5f; 

    if (mouse.down().contains("MouseRight"))
    {
        if (!editor_running || (editor_running && window.is_resized()))
        {
            setSens(window.pixel_size_in_meters().x,
                                window.pixel_size_in_meters().y);
            editor_running = true;
        }

        glm::i32vec2 offset = mouse.pos_delta();
        float theta = -static_cast<float>(offset.x) * getSens().x; //azimuth angle
        float phi = static_cast<float>(offset.y) * getSens().y; // polar angle

        turn(theta, phi);
    }
    
    auto front_vector = -bound_frame->getRotationAxisZ();
    bound_frame->setPosVec(target - (zoom * front_vector));
}