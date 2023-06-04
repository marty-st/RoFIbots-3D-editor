#include <gfx/obj_control.hpp>

void ObjectController::mouse_rotate(const osi::Mouse &mouse)
{
    // check for start at object
    if (!mouse.down().contains("MouseLeft"))
        return;

    glm::i32vec2 offset = mouse.pos_delta();
    float xoffset = static_cast<float>(offset.x);

    auto inv_rotation = glm::inverse(bound_frame->getRotationMat());
    glm::vec3 inv_rot_y = glm::column(inv_rotation, 1);
    bound_frame->rotateRotationQuat(glm::angleAxis(xoffset * step, inv_rot_y));
}