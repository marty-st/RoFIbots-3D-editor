#include <common/frame.hpp>

#include <algorithm>

/* PROTECTED */
Frame::Frame(glm::vec3 _position_vec, glm::vec3 rotation_vec, glm::vec3 _scale_vec)
: position_vec{_position_vec}, scale_vec{_scale_vec}
{    
    setRotationQuat(rotation_vec);
}

Frame::Frame(glm::vec3 _position_vec, glm::quat _rotation_quat, glm::vec3 _scale_vec)
: position_vec{_position_vec}, rotation_quat{glm::normalize(_rotation_quat)}, scale_vec(_scale_vec) {}

Frame::Frame(const Frame &other)
{
    position_vec = other.position_vec;
    rotation_quat = other.rotation_quat;
    scale_vec = other.scale_vec;
    model_world = other.model_world == nullptr ? nullptr : std::make_unique<glm::mat4>(*other.model_world);
}

Frame::Frame(const Frame &&other)
{
    position_vec = other.position_vec;
    rotation_quat = other.rotation_quat;
    scale_vec = other.scale_vec;
    model_world = std::move(other.model_world);
}

Frame& Frame::operator=(const Frame &other)
{
    position_vec = other.position_vec;
    rotation_quat = other.rotation_quat;
    scale_vec = other.scale_vec;
    model_world = other.model_world == nullptr ? nullptr : std::make_unique<glm::mat4>(*other.model_world);

    return *this;
}

Frame& Frame::operator=(const Frame &&other)
{
    position_vec = other.position_vec;
    rotation_quat = other.rotation_quat;
    scale_vec = other.scale_vec;
    model_world = std::move(other.model_world);

    return *this;
}

glm::vec3 Frame::getPositionFromMat(glm::mat4 mat) const 
{ 
    return mat[3]; 
}

glm::vec3 Frame::getScaleFromMat(glm::mat4 mat) const
{ 
    glm::vec3 scale;
    for (int i = 0; i < 3; ++i)
        scale[i] = glm::length(glm::vec3(mat[i]));
    return scale;
}

glm::quat Frame::getRotationFromMat(glm::mat4 mat) const
{
    auto scale = getScaleFromMat(mat);
    const glm::mat3 rotation_mat(
        glm::vec3(mat[0]) / scale[0],
        glm::vec3(mat[1]) / scale[1],
        glm::vec3(mat[2]) / scale[2]);
    return glm::quat_cast(rotation_mat);
}

void Frame::decomposeModelMat(const glm::mat4& mat, glm::vec3& position, glm::quat& rotation, glm::vec3& scale)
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

/* PUBLIC */
frame_ptr Frame::create(glm::vec3 _position_vec, glm::vec3 rotation_vec, glm::vec3 _scale_vec)
{
    return std::make_shared<Frame>(_position_vec, rotation_vec, _scale_vec);
}

frame_ptr Frame::create(glm::vec3 _position_vec, glm::quat _rotation_quat, glm::vec3 _scale_vec)
{
    return std::make_shared<Frame>(_position_vec, _rotation_quat, _scale_vec);
}

/* GETTERS */
    /* LOCAL */
glm::vec3 Frame::getPositionLocal() const { return position_vec; }
glm::quat Frame::getRotationLocal() const { return rotation_quat; }
glm::vec3 Frame::getScaleLocal() const { return scale_vec; }

glm::vec3 Frame::getRotationAxisXLocal() const { return glm::normalize(glm::column(glm::toMat3(rotation_quat), 0)); }
glm::vec3 Frame::getRotationAxisYLocal() const { return glm::normalize(glm::column(glm::toMat3(rotation_quat), 1)); }
glm::vec3 Frame::getRotationAxisZLocal() const { return glm::normalize(glm::column(glm::toMat3(rotation_quat), 2)); }

glm::mat4 Frame::getTranslationMatLocal() const { return glm::translate(glm::mat4(1.0f), position_vec); }
glm::mat4 Frame::getRotationMatLocal() const { return glm::toMat4(rotation_quat); }
glm::mat4 Frame::getInverseRotationMatLocal() const { return glm::inverse(getRotationMatLocal()); }
glm::mat4 Frame::getScaleMatLocal() const { return glm::scale(glm::mat4(1.0f), scale_vec); }

glm::mat4 Frame::getModelMatLocal() const { return getTranslationMatLocal() * getRotationMatLocal() * getScaleMatLocal(); }
glm::mat4 Frame::getInverseModelMatLocal() const { return glm::inverse(getModelMatLocal()); }

    /* WORLD */
glm::vec3 Frame::getPositionWorld() const { return getPositionFromMat(getModelMatWorld()); }
glm::quat Frame::getRotationWorld() const { return getRotationFromMat(getModelMatWorld()); }
glm::vec3 Frame::getScaleWorld() const { return getScaleFromMat(getModelMatWorld()); }

glm::vec3 Frame::getRotationAxisXWorld() const { return glm::normalize(glm::column(glm::toMat3(getRotationWorld()), 0)); }
glm::vec3 Frame::getRotationAxisYWorld() const { return glm::normalize(glm::column(glm::toMat3(getRotationWorld()), 1)); }
glm::vec3 Frame::getRotationAxisZWorld() const { return glm::normalize(glm::column(glm::toMat3(getRotationWorld()), 2)); }

glm::mat4 Frame::getTranslationMatWorld() const { return glm::translate(glm::mat4(1.0f), getPositionFromMat(getModelMatWorld())); }
glm::mat4 Frame::getRotationMatWorld() const { return glm::toMat4(getRotationFromMat(getModelMatWorld())); }
glm::mat4 Frame::getInverseRotationMatWorld() const { return glm::inverse(getRotationMatWorld()); }
glm::mat4 Frame::getScaleMatWorld() const { return glm::scale(glm::mat4(1.0f), getScaleFromMat(getModelMatWorld())); }

glm::mat4 Frame::getModelMatWorld() const 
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
glm::mat4 Frame::getInverseModelMatWorld() const { return glm::inverse(getModelMatWorld()); }
glm::mat4 Frame::getParentModelMatWorld() const { return !parent.expired() ? parent.lock()->getModelMatWorld() : glm::mat4(1.0f); }

/* SETTERS */
    /* LOCAL */
void Frame::setPosVec(glm::vec3 _position_vec) 
{ 
    position_vec = _position_vec; 
    invalidateModelMatWorld(); 
}
void Frame::translatePosVec(glm::vec3 direction) 
{ 
    position_vec += direction; 
    invalidateModelMatWorld(); 
}
void Frame::setRotationQuat(glm::vec3 rotation_vec) 
{ 
    rotation_quat = glm::normalize(glm::tquat(glm::radians(rotation_vec))); 
    invalidateModelMatWorld(); 
}
void Frame::setRotationQuat(glm::quat _rotation_quat) 
{ 
    rotation_quat = glm::normalize(_rotation_quat); 
    invalidateModelMatWorld(); 
}
void Frame::rotateRotationQuat(glm::vec3 added_rotation) 
{ 
    rotation_quat = glm::normalize(glm::tquat(glm::radians(added_rotation)) * rotation_quat); 
    invalidateModelMatWorld(); 
}
void Frame::rotateRotationQuat(glm::quat added_rotation) 
{ 
    rotation_quat = glm::normalize(added_rotation * rotation_quat); 
    invalidateModelMatWorld(); 
}
void Frame::setScale(glm::vec3 _scale_vec) 
{ 
    scale_vec = _scale_vec; 
    invalidateModelMatWorld(); 
}

    /* WORLD */
void Frame::translatePosVecWorld(glm::vec3 direction) 
{ 
    position_vec += glm::vec3(glm::inverse(getParentModelMatWorld()) * glm::vec4(direction, 0.0f)); 
    invalidateModelMatWorld(); 
}

void Frame::normalizeQuat() { rotation_quat = glm::normalize(rotation_quat); }

/* WORLD MODEL MATRIX SETTERS */
void Frame::setModelMatWorld(glm::mat4 _model_world) const { model_world = std::make_unique<glm::mat4>(_model_world); }
void Frame::invalidateModelMatWorld() const 
{ 
    for (auto &child : children)
        child->invalidateModelMatWorld();

    model_world = nullptr;
}

/* FRAME HIERARCHY METHODS */
void Frame::addChild(frame_ptr child) 
{
    children.emplace_back(child); 
    // child->setParent(shared_from_this());
}

void Frame::removeChild(frame_ptr child) 
{
    child->removeParent();
    children.erase(std::find(children.begin(), children.end(), child)); 
}
void Frame::setChildren(std::vector<frame_ptr> _children) { children = _children; }

void Frame::setParent(frame_weak_ptr _parent) 
{
    parent = _parent; 
    // parent.lock()->addChild(shared_from_this());
    invalidateModelMatWorld();
}
void Frame::removeParent() 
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