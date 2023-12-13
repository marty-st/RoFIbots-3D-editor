#ifndef CONNECTOR_INCLUDED
#define CONNECTOR_INCLUDED

#include <common/frame.hpp>
#include <common/objectbase.hpp>
#include <utils/assumptions.hpp>

#include <memory>
#include <utility>

using frame_ptr = std::shared_ptr<Frame>;

namespace rofi
{
class Connector;
class Voxel;
using voxel_ptr = std::shared_ptr<Voxel>;
using voxel_weak_ptr = std::weak_ptr<Voxel>;
using connector_weak_ptr = std::weak_ptr<Connector>;

    enum class side { x_pos, x_neg, y_pos, y_neg, z_pos, z_neg, undefined };
    enum class connector_type {fixed, open, rotation, shared_rotation, empty};

class Connector : public ObjectBase
{
    frame_ptr frame;

    // NOTE: friends do not get inherited
    friend class VoxelGraph;
protected:
    std::pair<voxel_weak_ptr, voxel_weak_ptr> connection = std::pair(voxel_weak_ptr(), voxel_weak_ptr());
    std::pair<enum class side, enum class side> voxel_side = std::pair(side::undefined, side::undefined);

    virtual void connectVoxel(enum class side s, voxel_weak_ptr voxel);
    virtual void disconnectVoxel(voxel_weak_ptr voxel);
    virtual void disconnectVoxel(enum class side s);

public:
    Connector(frame_ptr _frame) : frame{_frame} {}
    Connector(Frame _frame) : frame{std::make_shared<Frame>(_frame)} {}
    Connector(glm::vec3 position, glm::quat rotation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f)) : frame{std::make_shared<Frame>(position, rotation)} {}

    // Constructor with initial connection
    // Connector(voxel_ptr voxel, frame_ptr _frame) : frame{_frame}, connection{std::pair(voxel, voxel_weak_ptr())} {}
    // Connector(voxel_ptr voxel, Frame _frame) : frame{std::make_shared<Frame>(_frame)}, connection{std::pair(voxel, voxel_weak_ptr())} {}
    // Connector(voxel_ptr voxel, glm::vec3 position, glm::quat rotation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f)) 
    // : frame{std::make_shared<Frame>(position, rotation)}, connection{std::pair(voxel, voxel_weak_ptr())} {}

    // Constructor with both connections
    // Connector(voxel_ptr fst, voxel_ptr snd, frame_ptr _frame) : frame{_frame}, connection{std::pair(fst, snd)} {}
    // Connector(voxel_ptr fst, voxel_ptr snd, Frame _frame) : frame{std::make_shared<Frame>(_frame)}, connection{std::pair(fst, snd)} {}
    // Connector(voxel_ptr fst, voxel_ptr snd, glm::vec3 position, glm::quat rotation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f)) 
    // : frame{std::make_shared<Frame>(position, rotation)}, connection{std::pair(fst, snd)} {}

    bool isFull() const { return !connection.first.expired() && !connection.second.expired(); }
    bool isEmpty() const { return connection.first.expired() && connection.second.expired(); }
    virtual bool isStranded() const { return isEmpty(); }

    frame_ptr getFrame() { return frame; }
    voxel_weak_ptr getOppositeConnection();
    voxel_weak_ptr getOppositeConnection(enum class side s);
    const std::pair<voxel_weak_ptr, voxel_weak_ptr> &getConnection() { return connection; }
    const std::pair<enum class side, enum class side> &getVoxelSide() { return voxel_side; }

    virtual const connector_type getType(voxel_weak_ptr) const = 0;
    virtual const connector_type getType(bool from_fst_voxel) const = 0;

    virtual ~Connector() = default;
};

class FixedConnector : public Connector
{
public:
    using Connector::Connector;
    const connector_type getType(voxel_weak_ptr) const override { return connector_type::fixed; }
    const connector_type getType(bool from_fst_voxel) const override { return connector_type::fixed; }
    bool isStranded() const override { return !isFull(); }
};

class OpenConnector : public Connector
{
    bool occupied = false;
public:
    using Connector::Connector;
    const connector_type getType(voxel_weak_ptr) const override { return connector_type::open; }
    const connector_type getType(bool from_fst_voxel) const override { return connector_type::open; }
    bool isStranded() const override { return false; }
};

class RotationConnector : public Connector
{
    glm::vec3 rotation_axis;

    bool is_head;
    std::pair<connector_weak_ptr, connector_weak_ptr> bound_connectors = std::pair(connector_weak_ptr(), connector_weak_ptr());

    enum class connector_type semantic_type = connector_type::empty;
    float neg_rotation_limit = -90.0f;
    float pos_rotation_limit = 90.0f;
    // connector_weak_ptr semantic_connector = connector_weak_ptr();

    // void connectVoxel(enum class side s, voxel_weak_ptr voxel) override;
    // void disconnectVoxel(voxel_weak_ptr voxel) override;

public:
    using Connector::Connector;
    RotationConnector(frame_ptr _frame, glm::vec3 _rotation_axis, bool _is_head) 
    : Connector(_frame), rotation_axis{_rotation_axis}, is_head{_is_head} {}
    RotationConnector(Frame _frame, glm::vec3 _rotation_axis, bool _is_head) 
    : Connector(_frame), rotation_axis{_rotation_axis}, is_head{_is_head} {}
    RotationConnector(glm::vec3 position, glm::quat rotation, glm::vec3 _rotation_axis, bool _is_head)
    : Connector(position, rotation), rotation_axis{_rotation_axis}, is_head{_is_head} {}

    const enum class connector_type getType(voxel_weak_ptr from_voxel) const override
    {
        if (connection.first.expired())
        return connector_type::rotation;

        if (from_voxel.expired())
            return semantic_type;

        // This expects, that host Voxel of Rotation connector is always first in pair
        return from_voxel.lock() == connection.first.lock() ? connector_type::rotation : semantic_type;
    }
    const connector_type getType(bool from_fst_voxel) const override { return from_fst_voxel == true ? connector_type::rotation : semantic_type; }
    void setSemanticType(connector_type _semantic_type) { semantic_type = _semantic_type; }

    float &getNegRotationLimit() { return neg_rotation_limit; }
    float &getPosRotationLimit() { return pos_rotation_limit; }

    bool isStranded() const override { return connection.first.expired(); }

    // connector_weak_ptr getSemanticConnector() const { return semantic_connector; }
    // void setSemanticConnector(connector_weak_ptr _semantic_connector) { semantic_connector = _semantic_connector; }

    bool isHead() const { return is_head; }
    bool isParentVoxel(voxel_weak_ptr voxel) const;

    const glm::vec3 &getRotationAxis() const { return rotation_axis; }
    void setRotationAxis(glm::vec3 &_rotation_axis) { rotation_axis = _rotation_axis; }

    const std::pair<connector_weak_ptr, connector_weak_ptr> &getBoundConnectors() const { return bound_connectors; }
    void setBoundConnectors(connector_weak_ptr fst, connector_weak_ptr snd) { bound_connectors.first = fst, bound_connectors.second = snd; }

    const connector_weak_ptr &getHead() const { return bound_connectors.first; }
};

class SharedRotationConnector : public Connector
{
    glm::vec3 rotation_axis;

    // void connectVoxel(enum class side s, voxel_weak_ptr voxel) override;
public:
    using Connector::Connector;
    SharedRotationConnector(frame_ptr _frame, glm::vec3 _rotation_axis) 
    : Connector(_frame), rotation_axis{_rotation_axis} {}
    SharedRotationConnector(Frame _frame, glm::vec3 _rotation_axis) 
    : Connector(_frame), rotation_axis{_rotation_axis} {}
    SharedRotationConnector(glm::vec3 position, glm::quat rotation, glm::vec3 _rotation_axis)
    : Connector(position, rotation), rotation_axis{_rotation_axis} {}

    const connector_type getType(voxel_weak_ptr) const override { return connector_type::shared_rotation; }
    const connector_type getType(bool from_fst_voxel) const override { return connector_type::shared_rotation; }
    bool isStranded() const override { return !isFull(); }

    const glm::vec3 &getRotationAxis() const { return rotation_axis; }
    void setRotationAxis(glm::vec3 _rotation_axis) { rotation_axis = _rotation_axis; }
};

enum class side vec_to_enum(glm::vec3 local_direction);
glm::vec3 enum_to_vec(enum class side s);

}

#endif