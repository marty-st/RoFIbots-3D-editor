#ifndef CONNECTOR_INCLUDED
#define CONNECTOR_INCLUDED

#include <common/frame.hpp>
#include <common/objectbase.hpp>
// #include <rofi/voxel.hpp>
#include <utils/assumptions.hpp>

#include <memory>
#include <utility>

using frame_ptr = std::shared_ptr<Frame>;

namespace rofi
{
class Voxel;
using voxel_ptr = std::shared_ptr<Voxel>;
using voxel_weak_ptr = std::weak_ptr<Voxel>;

    enum class side { x_pos, x_neg, y_pos, y_neg, z_pos, z_neg, undefined };
    enum class connector_type {fixed, open, rotation, shared_rotation};

class Connector : public ObjectBase
{
    frame_ptr frame;
    std::pair<voxel_weak_ptr, voxel_weak_ptr> connection = std::pair(voxel_weak_ptr(), voxel_weak_ptr());
    std::pair<enum class side, enum class side> voxel_side = std::pair(side::undefined, side::undefined);

    // NOTE: friends do not get inherited
    friend class VoxelGraph;

    void connectVoxel(enum class side s, voxel_weak_ptr voxel);
    void disconnectVoxel(voxel_weak_ptr voxel);
    void disconnectVoxel(enum class side s);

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
    voxel_weak_ptr getOtherConnection();
    const std::pair<voxel_weak_ptr, voxel_weak_ptr> &getConnection() { return connection; }
    const std::pair<enum class side, enum class side> &getVoxelSide() { return voxel_side; }

    virtual ~Connector() = default;
};

class FixedConnector : public Connector
{
public:
    using Connector::Connector;
};

class OpenConnector : public Connector
{
    bool occupied = false;
public:
    bool isStranded() const override { return false; }
    using Connector::Connector;
};

class RotationConnector : public Connector
{
    glm::vec3 rotation_axis;
    enum class side default_side;
    enum class side current_side;

    bool is_connected = false;

public:
    using Connector::Connector;
    const glm::vec3 &getRotationAxis() const { return rotation_axis; }
    void setRotationAxis(glm::vec3 &_rotation_axis) { rotation_axis = _rotation_axis; }
};

class SharedRotationConnector : public Connector
{
    glm::vec3 rotation_axis;
public:
    using Connector::Connector;
    const glm::vec3 &getRotationAxis() const { return rotation_axis; }
    void setRotationAxis(glm::vec3 _rotation_axis) { rotation_axis = _rotation_axis; }

    bool isStranded() const override { return !isFull(); }
};

enum class side vec_to_enum(glm::vec3 local_direction);
glm::vec3 enum_to_vec(enum class side s);

}

#endif