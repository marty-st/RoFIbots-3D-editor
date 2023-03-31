#ifndef FRAME_INCLUDED
#define FRAME_INCLUDED

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>

class Frame
{
    glm::vec3 positionVec = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::quat rotationQuat;

public:
    Frame(glm::vec3 position, glm::vec3 rotation)
     : positionVec{position}, rotationQuat{glm::quat(rotation)} {}
    
    glm::vec3 getPosition() { return positionVec; }
    glm::quat getRotation() { return rotationQuat; }
    glm::mat4 getRotationMat() { return glm::toMat4(rotationQuat); }

    void setPositionVec(glm::vec3 new_position) { positionVec = new_position; }
    void setrotationQuat(glm::vec3 new_rotation) { rotationQuat = glm::quat(new_rotation); }
};

#endif