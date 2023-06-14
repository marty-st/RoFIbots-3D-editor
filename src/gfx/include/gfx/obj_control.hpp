#ifndef OBJ_CONTROL_INCLUDED
#define OBJ_CONTROL_INCLUDED

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <gfx/control.hpp>
#include <gfx/frame.hpp>
#include <unordered_set>
#include <string>

#include <osi/mouse.hpp>

class ObjectController : public Controller
{
public:
    using Controller::Controller;

    glm::vec3 getFrontVec() const override { return glm::vec3(0.0f, 0.0f, -1.0f); }
    glm::vec3 getUpVec() const override { return glm::vec3(0.0f, 1.0f, 0.0f); }

    void mouse_rotate(const osi::Mouse &mouse);
    glm::vec3 make_path(glm::vec3 &new_pos, glm::vec3 &prev_plane_intersect, bool &object_moving);
    void mouse_horizontal_move(const glm::vec3 &rayPosition, const glm::vec3 &rayDirection, glm::vec3 &prev_plane_intersect, bool &object_moving);
    void mouse_elevation_move(const glm::vec3 &rayPosition, const glm::vec3 &rayDirection, const glm::quat &cameraRotation, glm::vec3 &prev_plane_intersect, bool &object_moving);
};


#endif