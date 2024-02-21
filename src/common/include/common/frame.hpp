#ifndef FRAME_INCLUDED
#define FRAME_INCLUDED

#include <utils/math.hpp>

#include <algorithm>
#include <memory>
#include <vector>

class Frame;

using frame_ptr = std::shared_ptr<Frame>;
using frame_weak_ptr = std::weak_ptr<Frame>;

class Frame : public std::enable_shared_from_this<Frame>
{
protected:
    glm::vec3 position_vec;
    glm::quat rotation_quat;
    glm::vec3 scale_vec;

    mutable std::unique_ptr<glm::mat4> model_world = nullptr;

    std::vector<frame_ptr> children;
    frame_weak_ptr parent = std::weak_ptr<Frame>();

    /* HELPER FUNCTIONS */
    glm::vec3 getPositionFromMat(glm::mat4 mat) const { return mat[3]; }
    glm::vec3 getScaleFromMat(glm::mat4 mat) const
    { 
        glm::vec3 scale;
        for (int i = 0; i < 3; ++i)
            scale[i] = glm::length(glm::vec3(mat[i]));
        return scale;
    }

    glm::quat getRotationFromMat(glm::mat4 mat) const
    {
        auto scale = getScaleFromMat(mat);
        const glm::mat3 rotation_mat(
            glm::vec3(mat[0]) / scale[0],
            glm::vec3(mat[1]) / scale[1],
            glm::vec3(mat[2]) / scale[2]);
        return glm::quat_cast(rotation_mat);
    }
public:
    static std::shared_ptr<Frame> create(glm::vec3 _position_vec = glm::vec3(0.0f), 
                                        glm::vec3 rotation_vec = glm::vec3(0.0f),
                                        glm::vec3 _scale_vec = glm::vec3(1.0f));
    Frame(glm::vec3 _position_vec = glm::vec3(0.0f), 
          glm::vec3 rotation_vec = glm::vec3(0.0f),
          glm::vec3 _scale_vec = glm::vec3(1.0f))
     : position_vec{_position_vec}, scale_vec{_scale_vec}
    {    
        setRotationQuat(rotation_vec);
    }

    Frame(glm::vec3 _position_vec,
          glm::quat _rotation_quat,
          glm::vec3 _scale_vec = glm::vec3(1.0f))
     : position_vec{_position_vec}, rotation_quat{glm::normalize(_rotation_quat)}, scale_vec(_scale_vec) {}

    Frame(const Frame &other)
    {
        position_vec = other.position_vec;
        rotation_quat = other.rotation_quat;
        scale_vec = other.scale_vec;
        model_world = other.model_world == nullptr ? nullptr : std::make_unique<glm::mat4>(*other.model_world);
    }

    Frame(const Frame &&other)
    {
        position_vec = other.position_vec;
        rotation_quat = other.rotation_quat;
        scale_vec = other.scale_vec;
        model_world = std::move(other.model_world);
    }

    Frame &operator=(const Frame &other)
    {
        position_vec = other.position_vec;
        rotation_quat = other.rotation_quat;
        scale_vec = other.scale_vec;
        model_world = other.model_world == nullptr ? nullptr : std::make_unique<glm::mat4>(*other.model_world);
    }

    Frame &operator=(const Frame &&other)
    {
        position_vec = other.position_vec;
        rotation_quat = other.rotation_quat;
        scale_vec = other.scale_vec;
        model_world = std::move(other.model_world);
    }

    ~Frame() = default;

    /* GETTERS */
        /* LOCAL */
    glm::vec3 getPositionLocal() const { return position_vec; }
    glm::quat getRotationLocal() const { return rotation_quat; }
    glm::vec3 getScaleLocal() const { return scale_vec; }

    glm::vec3 getRotationAxisXLocal() const { return glm::normalize(glm::column(glm::toMat3(rotation_quat), 0)); }
    glm::vec3 getRotationAxisYLocal() const { return glm::normalize(glm::column(glm::toMat3(rotation_quat), 1)); }
    glm::vec3 getRotationAxisZLocal() const { return glm::normalize(glm::column(glm::toMat3(rotation_quat), 2)); }

    glm::mat4 getTranslationMatLocal() const { return glm::translate(glm::mat4(1.0f), position_vec); }
    glm::mat4 getRotationMatLocal() const { return glm::toMat4(rotation_quat); }
    glm::mat4 getInverseRotationMatLocal() const { return glm::inverse(getRotationMatLocal()); }
    glm::mat4 getScaleMatLocal() const { return glm::scale(glm::mat4(1.0f), scale_vec); }

    glm::mat4 getModelMatLocal() const { return getTranslationMatLocal() * getRotationMatLocal() * getScaleMatLocal(); }
    glm::mat4 getInverseModelMatLocal() const { return glm::inverse(getModelMatLocal()); }

        /* WORLD */
    glm::vec3 getPositionWorld() const { return getPositionFromMat(getModelMatWorld()); }
    glm::quat getRotationWorld() const { return getRotationFromMat(getModelMatWorld()); }
    glm::vec3 getScaleWorld() const { return getScaleFromMat(getModelMatWorld()); }

    glm::vec3 getRotationAxisXWorld() const { return glm::normalize(glm::column(glm::toMat3(getRotationWorld()), 0)); }
    glm::vec3 getRotationAxisYWorld() const { return glm::normalize(glm::column(glm::toMat3(getRotationWorld()), 1)); }
    glm::vec3 getRotationAxisZWorld() const { return glm::normalize(glm::column(glm::toMat3(getRotationWorld()), 2)); }

    glm::mat4 getTranslationMatWorld() const { return glm::translate(glm::mat4(1.0f), getPositionFromMat(getModelMatWorld())); }
    glm::mat4 getRotationMatWorld() const { return glm::toMat4(getRotationFromMat(getModelMatWorld())); }
    glm::mat4 getInverseRotationMatWorld() const { return glm::inverse(getRotationMatWorld()); }
    glm::mat4 getScaleMatWorld() const { return glm::scale(glm::mat4(1.0f), getScaleFromMat(getModelMatWorld())); }

    glm::mat4 getModelMatWorld() const 
    {
        if (!model_world)
        {
            if (parent.expired())
                setModelMatWorld(getModelMatLocal());
            else
                setModelMatWorld(parent.lock()->getModelMatWorld() * getModelMatLocal());

            return *model_world;
        }

        return *model_world;
    }
    glm::mat4 getInverseModelMatWorld() const { return glm::inverse(getModelMatWorld()); }

    glm::mat4 getParentModelMatWorld() const { return !parent.expired() ? parent.lock()->getModelMatWorld() : glm::mat4(1.0f); }

    /* SETTERS */

    void setPosVec(glm::vec3 _position_vec) { position_vec = _position_vec; invalidateModelMatWorld(); }
    void translatePosVec(glm::vec3 direction) { position_vec += direction; invalidateModelMatWorld(); }
    void setRotationQuat(glm::vec3 rotation_vec) { rotation_quat = glm::normalize(glm::tquat(glm::radians(rotation_vec))); invalidateModelMatWorld(); }
    void setRotationQuat(glm::quat _rotation_quat) { rotation_quat = glm::normalize(_rotation_quat); invalidateModelMatWorld(); }
    void rotateRotationQuat(glm::vec3 added_rotation) { rotation_quat = glm::normalize(glm::tquat(glm::radians(added_rotation)) * rotation_quat); invalidateModelMatWorld(); }
    void rotateRotationQuat(glm::quat added_rotation) { rotation_quat = glm::normalize(added_rotation * rotation_quat); invalidateModelMatWorld(); }
    void setScale(glm::vec3 _scale_vec) { scale_vec = _scale_vec; invalidateModelMatWorld(); }

    void translatePosVecWorld(glm::vec3 direction) { position_vec += glm::vec3(glm::inverse(getParentModelMatWorld()) * glm::vec4(direction, 0.0f)); invalidateModelMatWorld(); }

    void normalizeQuat() { rotation_quat = glm::normalize(rotation_quat); } 

    /* WORLD MODEL MATRIX SETTERS */

    void setModelMatWorld(glm::mat4 _model_world) const { model_world = std::make_unique<glm::mat4>(_model_world); }
    void invalidateModelMatWorld() const 
    { 
        for (auto &child : children)
            child->invalidateModelMatWorld();

        model_world = nullptr;
    }

    /* FRAME HIERARCHY METHODS */

    void decomposeModelMat(const glm::mat4& mat, glm::vec3& position, glm::quat& rotation, glm::vec3& scale)
    {
        position = mat[3];
        for(int i = 0; i < 3; ++i)
            scale[i] = glm::length(glm::vec3(mat[i]));

        const glm::mat3 rotation_mat(
            glm::vec3(mat[0]) / scale[0],
            glm::vec3(mat[1]) / scale[1],
            glm::vec3(mat[2]) / scale[2]);
        rotation = glm::quat_cast(rotation_mat);
    }

    void addChild(frame_ptr child) 
    {
        children.emplace_back(child); 
        // child->setParent(shared_from_this());
    }
    void addChild(Frame child) { addChild(std::make_shared<Frame>(child)); }

    void removeChild(frame_ptr child) 
    {
        child->removeParent();
        children.erase(std::find(children.begin(), children.end(), child)); 
    }
    void setChildren(std::vector<frame_ptr> _children) { children = _children; }

    void setParent(frame_weak_ptr _parent) 
    {
        parent = _parent; 
        // parent.lock()->addChild(shared_from_this());
        invalidateModelMatWorld();
    }
    void removeParent() 
    {
        glm::vec3 position;
        glm::quat rotation; 
        glm::vec3 scale;
        decomposeModelMat(getModelMatWorld(), position, rotation, scale);
        
        setPosVec(position);
        setRotationQuat(rotation);
        setScale(scale);

        parent.reset(); 
        invalidateModelMatWorld();
    }
};

#endif