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

    Frame(Frame &f)
    {
        positionVec = f.getPosition();
        rotationQuat = f.getRotation();
        scaleVec = f.getScale();
    }

    Frame(Frame &&f)
    {
        positionVec = f.getPosition();
        rotationQuat = f.getRotation();
        scaleVec = f.getScale();
    }

    Frame& operator=(Frame &f)
    {
        positionVec = f.getPosition();
        rotationQuat = f.getRotation();
        scaleVec = f.getScale();
        return *this;
    }

    Frame& operator=(Frame &&f)
    {
        positionVec = f.getPosition();
        rotationQuat = f.getRotation();
        scaleVec = f.getScale();
        return *this;
    }

    // ~Frame() = 0;

    glm::vec3 getPosition() { return positionVec; }
    glm::quat getRotation() { return rotationQuat; }
    glm::vec3 getScale() { return scaleVec; }

    glm::vec3 getRotationAxisX() { return glm::column(glm::toMat3(rotationQuat), 0); }
    glm::vec3 getRotationAxisY() { return glm::column(glm::toMat3(rotationQuat), 1); }
    glm::vec3 getRotationAxisZ() { return glm::column(glm::toMat3(rotationQuat), 2); }

    glm::mat4 getTranslationMat() { return glm::translate(glm::mat4(1.0f), positionVec); }
    glm::mat4 getRotationMat() { return glm::toMat4(rotationQuat); }
    glm::mat4 getScaleMat() { return glm::scale(glm::mat4(1.0f), scaleVec); }

    glm::mat4 getModelMat() { return getTranslationMat() * getRotationMat() * getScaleMat(); }
    glm::mat4 getViewMat() { return glm::inverse(getModelMat()); }

    void setPosVec(glm::vec3 new_position) { positionVec = new_position; }
    void translatePosVec(glm::vec3 direction) { positionVec += direction; }
    void setRotationQuat(glm::vec3 new_rotation) { rotationQuat = glm::tquat(glm::radians(new_rotation)); }
    void setRotationQuat(glm::quat new_rotation) { rotationQuat = new_rotation; }
    void rotateRotationQuat(glm::vec3 rotation) { rotationQuat *= glm::tquat(glm::radians(rotation)); }
    void rotateRotationQuat(glm::quat rotation) { rotationQuat *= rotation; }
    void setScale(glm::vec3 new_scale) { scaleVec = new_scale; }
};

#endif