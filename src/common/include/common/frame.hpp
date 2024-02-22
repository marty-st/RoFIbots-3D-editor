#ifndef FRAME_INCLUDED
#define FRAME_INCLUDED

#include <utils/math.hpp>

#include <memory>
#include <vector>

class Frame;

using frame_ptr = std::shared_ptr<Frame>;
using frame_weak_ptr = std::weak_ptr<Frame>;

// struct MakeSharedEnabler;

class Frame : public std::enable_shared_from_this<Frame>
{
// private:
//     struct MakeSharedEnabler;

protected:
    glm::vec3 position_vec;
    glm::quat rotation_quat;
    glm::vec3 scale_vec;

    mutable std::unique_ptr<glm::mat4> model_world = nullptr;

    std::vector<frame_ptr> children;
    frame_weak_ptr parent = std::weak_ptr<Frame>();

        /* HELPER FUNCTIONS */
    glm::vec3 getPositionFromMat(glm::mat4 mat) const;
    glm::vec3 getScaleFromMat(glm::mat4 mat) const;
    glm::quat getRotationFromMat(glm::mat4 mat) const;
    void decomposeModelMat(const glm::mat4& mat, glm::vec3& position, glm::quat& rotation, glm::vec3& scale);

    Frame(const Frame &other);
    Frame(const Frame &&other);

    Frame &operator=(const Frame &other);
    Frame &operator=(const Frame &&other);

public:
    Frame(glm::vec3 _position_vec = glm::vec3(0.0f), 
          glm::vec3 rotation_vec = glm::vec3(0.0f),
          glm::vec3 _scale_vec = glm::vec3(1.0f));
    Frame(glm::vec3 _position_vec,
          glm::quat _rotation_quat,
          glm::vec3 _scale_vec = glm::vec3(1.0f));
    ~Frame() = default;
    
    static frame_ptr create(glm::vec3 _position_vec = glm::vec3(0.0f), 
                                         glm::vec3 rotation_vec = glm::vec3(0.0f),
                                         glm::vec3 _scale_vec = glm::vec3(1.0f));

    static frame_ptr create(glm::vec3 _position_vec,
                                         glm::quat _rotation_quat,
                                         glm::vec3 _scale_vec = glm::vec3(1.0f));

    /* GETTERS */
        /* LOCAL */
    glm::vec3 getPositionLocal() const;
    glm::quat getRotationLocal() const;
    glm::vec3 getScaleLocal() const;

    glm::vec3 getRotationAxisXLocal() const;
    glm::vec3 getRotationAxisYLocal() const;
    glm::vec3 getRotationAxisZLocal() const;

    glm::mat4 getTranslationMatLocal() const;
    glm::mat4 getRotationMatLocal() const;
    glm::mat4 getInverseRotationMatLocal() const;
    glm::mat4 getScaleMatLocal() const;

    glm::mat4 getModelMatLocal() const;
    glm::mat4 getInverseModelMatLocal() const;

        /* WORLD */
    glm::vec3 getPositionWorld() const;
    glm::quat getRotationWorld() const;
    glm::vec3 getScaleWorld() const;

    glm::vec3 getRotationAxisXWorld() const;
    glm::vec3 getRotationAxisYWorld() const;
    glm::vec3 getRotationAxisZWorld() const;

    glm::mat4 getTranslationMatWorld() const;
    glm::mat4 getRotationMatWorld() const;
    glm::mat4 getInverseRotationMatWorld() const;
    glm::mat4 getScaleMatWorld() const;

    glm::mat4 getModelMatWorld() const;
    glm::mat4 getInverseModelMatWorld() const;

    glm::mat4 getParentModelMatWorld() const;

    /* SETTERS */

    void setPosVec(glm::vec3 _position_vec);
    void translatePosVec(glm::vec3 direction);
    void setRotationQuat(glm::vec3 rotation_vec);
    void setRotationQuat(glm::quat _rotation_quat);
    void rotateRotationQuat(glm::vec3 added_rotation);
    void rotateRotationQuat(glm::quat added_rotation);
    void setScale(glm::vec3 _scale_vec);

    void translatePosVecWorld(glm::vec3 direction);

    void normalizeQuat();

    /* WORLD MODEL MATRIX SETTERS */

    void setModelMatWorld(glm::mat4 _model_world) const;
    void invalidateModelMatWorld() const;

    /* FRAME HIERARCHY METHODS */

    void addChild(frame_ptr child);
    void removeChild(frame_ptr child);
    void setChildren(std::vector<frame_ptr> _children);

protected:

    void setParent(frame_weak_ptr _parent);
    void removeParent();
};

// struct Frame::MakeSharedEnabler : public Frame 
// {
//     MakeSharedEnabler(glm::vec3 _position_vec = glm::vec3(0.0f), 
//                       glm::vec3 rotation_vec = glm::vec3(0.0f),
//                       glm::vec3 _scale_vec = glm::vec3(1.0f)) : Frame(_position_vec, rotation_vec, _scale_vec) {}
//     MakeSharedEnabler(glm::vec3 _position_vec = glm::vec3(0.0f), 
//                       glm::quat _rotation_quat,
//                       glm::vec3 _scale_vec) : Frame(_position_vec, _rotation_quat, _scale_vec) {}
// };

#endif