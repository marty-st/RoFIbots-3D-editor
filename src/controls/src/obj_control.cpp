#include <controls/obj_control.hpp>

void ObjectController::forward()
{
    bound_frame->translatePosVec(step * getFrontVec());
}
void ObjectController::backward()
{
    bound_frame->translatePosVec(-step * getFrontVec());
}
void ObjectController::left()
{
    bound_frame->translatePosVec(-step * glm::normalize(glm::cross(getFrontVec(), getUpVec())));
}
void ObjectController::right()
{
    bound_frame->translatePosVec(step * glm::normalize(glm::cross(getFrontVec(), getUpVec())));
}
void ObjectController::up()
{
    bound_frame->translatePosVec(step * getUpVec());
}
void ObjectController::down()
{
    bound_frame->translatePosVec(-step * getUpVec());
}

void ObjectController::mouseRotate(const osi::Mouse &mouse)
{
    // TO DO: check for start at object?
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

void ObjectController::mouseHorizontalMove(const glm::vec3 &ray_position, const glm::vec3 &ray_direction, glm::vec3 &prev_plane_intersect, bool &object_moving)
{
    auto selection_y_pos = bound_frame->getPositionWorld().y;

    // NOTE: Worked incorrectly with normal (0, 1, 0)
    if (glm::dot(glm::vec3(0.0f, -1.0f, 0.0f), ray_direction) == 0)
        return;

    float t = -(glm::dot(glm::vec3(0.0f, -1.0f, 0.0f), ray_position) + selection_y_pos) / glm::dot(glm::vec3(0.0f, -1.0f, 0.0f), ray_direction);

    if (t < 0)      // No intersection
        return;
    if (t > 100.0f) // Far Plane
        t = 100.0f;
    
    glm::vec3 new_pos = ray_position + ray_direction * t;

    auto path = make_path(new_pos, prev_plane_intersect, object_moving);
    path.y = 0.0f;

    bound_frame->translatePosVecWorld(path);

    prev_plane_intersect = new_pos;
}

void ObjectController::mouseElevationMove(const glm::vec3 &ray_position, const glm::vec3 &ray_direction, const glm::quat &camera_rotation, glm::vec3 &prev_plane_intersect, bool &object_moving)
{
    auto at_object_vertical_plane = Frame::create(bound_frame->getPositionWorld(), camera_rotation);

    auto normal = glm::normalize(glm::cross(at_object_vertical_plane->getRotationAxisXWorld(), glm::vec3(0.0f, 1.0f, 0.0f)));
    auto d = glm::dot(normal, glm::vec3(0, 0, 0) - bound_frame->getPositionWorld()) / glm::length(normal);

    float t = -(glm::dot(normal, ray_position) + d) / glm::dot(normal, ray_direction);

    if (t < 0)      // No intersection
        return;
    if (t > 100.0f) // Far Plane
        t = 100.0f;
    
    glm::vec3 new_pos = ray_position + ray_direction * t;

    auto path = make_path(new_pos, prev_plane_intersect, object_moving);
    path.x = 0.0f;
    path.z = 0.0f;

    bound_frame->translatePosVecWorld(path);

    prev_plane_intersect = new_pos;
}

glm::vec3 make_path(glm::vec3 &new_pos, glm::vec3 &prev_plane_intersect, bool &object_moving)
{
    if (object_moving)
        return new_pos - prev_plane_intersect;
    
    prev_plane_intersect = new_pos;
    object_moving = true;
    return glm::vec3(0.0f, 0.0f, 0.0f);
}