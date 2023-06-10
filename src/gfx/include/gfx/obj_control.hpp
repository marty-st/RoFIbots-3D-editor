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
    void mouse_rotate(const osi::Mouse &mouse);
    void mouse_horizontal_move(const glm::vec3 &rayPosition, const glm::vec3 &rayDirection, glm::vec3 &prev_plane_intersect, bool & object_moving);
    void mouse_elevation_move(const glm::vec3 &rayPosition, const glm::vec3 &rayDirection, const glm::quat &cameraRotation, glm::vec3 &prev_plane_intersect, bool & object_moving);
};


#endif