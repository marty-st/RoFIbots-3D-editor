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

public:
    Frame(glm::vec3 position, glm::vec3 rotation)
     : positionVec{position}
    {    
        setrotationQuat(rotation);
    }
    
    glm::vec3 getPosition() { return positionVec; }
    glm::quat getRotation() { return rotationQuat; }
    //get modelMatrix()
    //get inverse ( view) matice
    glm::mat4 getRotationMat() { return glm::toMat4(rotationQuat); }

    void setPositionVec(glm::vec3 new_position) { positionVec = new_position; }
    void setrotationQuat(glm::vec3 new_rotation) { rotationQuat *= glm::tquat(glm::radians(new_rotation)); }
    // rozdělit na set a rotate + translate
};

#endif