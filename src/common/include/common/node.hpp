#ifndef NODE_INCLUDED
#define NODE_INCLUDED

#include <utils/math.hpp>
#include <common/objectbase.hpp>

#include <memory>
#include <vector>

class Node;

using node_ptr = std::shared_ptr<Node>;
using node_weak_ptr = std::weak_ptr<Node>;

using objectbase_ptr = std::shared_ptr<ObjectBase>;

class Node
{

protected:
    glm::vec3 position_vec;
    glm::quat rotation_quat;
    glm::vec3 scale_vec;

    mutable std::unique_ptr<glm::mat4> model_world = nullptr;

    std::vector<node_ptr> children;
    node_weak_ptr parent = std::weak_ptr<Node>();

    std::vector<objectbase_ptr> objects;

        /* HELPER FUNCTIONS */
    glm::vec3 getPositionFromMat(glm::mat4 mat) const;
    glm::vec3 getScaleFromMat(glm::mat4 mat) const;
    glm::quat getRotationFromMat(glm::mat4 mat) const;
    void decomposeModelMat(const glm::mat4& mat, glm::vec3& position, glm::quat& rotation, glm::vec3& scale);

    Node(glm::vec3 const& _position_vec, glm::vec3 const& rotation_vec, glm::vec3 const& _scale_vec);
    Node(glm::vec3 const& _position_vec, glm::quat const& _rotation_quat, glm::vec3 const& _scale_vec);

private:

    Node(const Node &other) = delete;
    Node(const Node &&other) = delete;

    Node &operator=(const Node &other) = delete;
    Node &operator=(const Node &&other) = delete;

public:
    virtual ~Node() = default;
    
    static node_ptr create(glm::vec3 _position_vec = glm::vec3(0.0f), 
                                         glm::vec3 rotation_vec = glm::vec3(0.0f),
                                         glm::vec3 _scale_vec = glm::vec3(1.0f));

    static node_ptr create(glm::vec3 _position_vec,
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

    void setLocation(node_ptr other);

    /* WORLD MODEL MATRIX SETTERS */

    void setModelMatWorld(glm::mat4 _model_world) const;
    void invalidateModelMatWorld() const;

    /* Node HIERARCHY METHODS */

    node_weak_ptr getParent() const { return parent; }
    const std::vector<node_ptr> &getChildren() const { return children; }
    void addChild(node_ptr child);
    void removeChild(node_ptr child);
    void setChildren(std::vector<node_ptr> const& _children);

    const std::vector<objectbase_ptr> &getObjects() const { return objects; }
    void addObject(objectbase_ptr obj) { objects.emplace_back(obj); }

protected:

    void setParent(node_weak_ptr _parent);
    void removeParent();
};


#endif
