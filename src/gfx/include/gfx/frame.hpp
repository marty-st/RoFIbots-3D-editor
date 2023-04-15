#ifndef FRAME_INCLUDED
#define FRAME_INCLUDED

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>
#include <vector>

class Frame
{
    glm::vec3 positionVec = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::quat rotationQuat = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
    // TO DO: scale

public:
    Frame(glm::vec3 position, glm::vec3 rotation = glm::vec3(0, 0, 0))
     : positionVec{position}
    {    
        setRotationQuat(rotation);
    }

    glm::vec3 getPosition() { return positionVec; }
    glm::quat getRotation() { return rotationQuat; }

    // Normalize?
    glm::vec3 getRotationAxisX() { return glm::vec3(glm::axis(rotationQuat).x, 0, 0); }
    glm::vec3 getRotationAxisY() { return glm::vec3(0, glm::axis(rotationQuat).y, 0); }
    glm::vec3 getRotationAxisZ() { return glm::vec3(0, 0, glm::axis(rotationQuat).z); }

    glm::mat4 getTranslationMat() { return glm::translate(glm::mat4(1.0f), positionVec); }
    glm::mat4 getRotationMat() { return glm::toMat4(rotationQuat); }

    glm::mat4 getModelMat() { return getTranslationMat() * getRotationMat(); }
    glm::mat4 getViewMat() { return glm::inverse(getModelMat()); }
    
    void setPosVec(glm::vec3 new_position) { positionVec = new_position; }
    void translatePosVec(glm::vec3 direction) { positionVec += direction; }
    void setRotationQuat(glm::vec3 new_rotation) { rotationQuat = glm::tquat(glm::radians(new_rotation)); }
    void rotateRotationQuat(glm::vec3 rotation) { rotationQuat *= glm::tquat(glm::radians(rotation)); }
};

#endif