#ifndef FRAME_INCLUDED
#define FRAME_INCLUDED

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>
#include <glm/gtc/matrix_access.hpp>
#include <vector>

class Frame
{
    glm::vec3 positionVec;
    glm::quat rotationQuat;
    glm::vec3 scaleVec;

public:
    Frame(glm::vec3 position = glm::vec3(0, 0, 0), 
          glm::vec3 rotation = glm::vec3(0, 0, 0),
          glm::vec3 scale = glm::vec3(1.0f, 1.0f, 1.0f))
     : positionVec{position}, scaleVec(scale)
    {    
        setRotationQuat(rotation);
    }

    Frame(glm::vec3 position,
          glm::quat rotation,
          glm::vec3 scale = glm::vec3(1.0f, 1.0f, 1.0f))
     : positionVec{position}, scaleVec(scale)
    {    
        setRotationQuat(rotation);
    }

    glm::vec3 getPosition() const { return positionVec; }
    glm::quat getRotation() const { return rotationQuat; }
    glm::vec3 getScale() const { return scaleVec; }

    glm::vec3 getRotationAxisX() const { return glm::normalize(glm::column(glm::toMat3(rotationQuat), 0)); }
    glm::vec3 getRotationAxisY() const { return glm::normalize(glm::column(glm::toMat3(rotationQuat), 1)); }
    glm::vec3 getRotationAxisZ() const { return glm::normalize(glm::column(glm::toMat3(rotationQuat), 2)); }

    glm::mat4 getTranslationMat() const { return glm::translate(glm::mat4(1.0f), positionVec); }
    glm::mat4 getRotationMat() const { return glm::toMat4(rotationQuat); }
    glm::mat4 getScaleMat() const { return glm::scale(glm::mat4(1.0f), scaleVec); }

    glm::mat4 getModelMat() const { return getTranslationMat() * getRotationMat() * getScaleMat(); }
    glm::mat4 getViewMat() const { return glm::inverse(getModelMat()); }

    void setPosVec(glm::vec3 new_position) { positionVec = new_position; }
    void translatePosVec(glm::vec3 direction) { positionVec += direction; }
    void setRotationQuat(glm::vec3 new_rotation) { rotationQuat = glm::normalize(glm::tquat(glm::radians(new_rotation))); normalizeQuat(); }
    void setRotationQuat(glm::quat new_rotation) { rotationQuat = glm::normalize(new_rotation); normalizeQuat(); }
    void rotateRotationQuat(glm::vec3 rotation) { rotationQuat *= glm::normalize(glm::tquat(glm::radians(rotation))); normalizeQuat(); }
    void rotateRotationQuat(glm::quat rotation) { rotationQuat *= glm::normalize(rotation); normalizeQuat(); }
    void setScale(glm::vec3 new_scale) { scaleVec = new_scale; }

    void normalizeQuat() { rotationQuat = glm::normalize(rotationQuat); } 
};

#endif