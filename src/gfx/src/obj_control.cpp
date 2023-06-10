#include <gfx/obj_control.hpp>

void ObjectController::mouse_rotate(const osi::Mouse &mouse)
{
    // check for start at object?
    if (!mouse.down().contains("MouseLeft"))
        return;

    glm::i32vec2 offset = mouse.pos_delta();
    float xoffset = static_cast<float>(offset.x);

    /* FUN FACT: This code worked correctly before the camera rotation was fixed */
    // auto inv_rotation = glm::inverse(bound_frame->getRotationMat());
    // glm::vec3 inv_rot_y = glm::column(inv_rotation, 1);
    // bound_frame->rotateRotationQuat(glm::angleAxis(xoffset * step, inv_rot_y));

    bound_frame->rotateRotationQuat(glm::angleAxis(xoffset * step, glm::vec3(0.0f, 1.0f, 0.0f)));
}

void ObjectController::mouse_horizontal_move(const glm::vec3 &rayPosition, const glm::vec3 &rayDirection, glm::vec3 &prev_plane_intersect, bool &object_moving)
{
    auto selection_y_pos = bound_frame->getPosition().y;

    // NOTE: Worked incorrectly with normal (0, 1, 0)
    if (glm::dot(glm::vec3(0.0f, -1.0f, 0.0f), rayDirection) == 0)
        return;

    float t = -(glm::dot(glm::vec3(0.0f, -1.0f, 0.0f), rayPosition) + selection_y_pos) / glm::dot(glm::vec3(0.0f, -1.0f, 0.0f), rayDirection);

    if (t < 0)      // No intersection
        return;
    if (t > 100.0f) // Far Plane
        t = 100.0f;
    
    glm::vec3 new_pos = rayPosition + rayDirection * t;

    glm::vec3 path;
    if (!object_moving)
    {
        prev_plane_intersect = new_pos;
        object_moving = true;
        path = glm::vec3(0.0f, 0.0f, 0.0f);
    }
    else
        path = new_pos - prev_plane_intersect;

    path.y = 0.0f;

    bound_frame->translatePosVec(path);

    prev_plane_intersect = new_pos;
}

void ObjectController::mouse_elevation_move(const glm::vec3 &rayPosition, const glm::vec3 &rayDirection, const glm::quat &cameraRotation, glm::vec3 &prev_plane_intersect, bool &object_moving)
{
    Frame atObjectVerticalPlane(bound_frame->getPosition(), cameraRotation);
    auto normal = glm::normalize(glm::cross(atObjectVerticalPlane.getRotationAxisX(), glm::vec3(0.0f, 1.0f, 0.0f)));
    auto d = glm::dot(normal, glm::vec3(0, 0, 0) - bound_frame->getPosition()) / glm::length(normal);

    float t = -(glm::dot(normal, rayPosition) + d) / glm::dot(normal, rayDirection);

    if (t < 0)      // No intersection
        return;
    if (t > 100.0f) // Far Plane
        t = 100.0f;
    
    glm::vec3 new_pos = rayPosition + rayDirection * t;

    glm::vec3 path;
    if (!object_moving)
    {
        prev_plane_intersect = new_pos;
        object_moving = true;
        path = glm::vec3(0.0f, 0.0f, 0.0f);
    }
    else
        path = new_pos - prev_plane_intersect;

    path.x = 0.0f;
    path.z = 0.0f;

    bound_frame->translatePosVec(path);

    prev_plane_intersect = new_pos;
}