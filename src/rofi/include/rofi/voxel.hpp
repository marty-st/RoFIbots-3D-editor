#ifndef VOXEL_INCLUDED
#define VOXEL_INCLUDED


#include <common/frame.hpp>
#include <common/objectbase.hpp>
#include <rofi/connector.hpp>
#include <utils/math.hpp>

#include <map>
#include <memory>

using frame_ptr = std::shared_ptr<Frame>;

namespace rofi
{
class Connector;
enum class side vec_to_enum(glm::vec3 local_direction);

using connector_weak_ptr = std::weak_ptr<Connector>;

class Voxel : public ObjectBase
{
    frame_ptr frame;
    std::map<enum class side, connector_weak_ptr> connections;


    using enum connector_type;
    std::map<const enum class side, std::map<const enum class rofi::connector_type, bool>> slots = {
    {side::x_pos, {{fixed, true}, {open, true}, {rotation, true}, {shared_rotation, true}}},
    {side::x_neg, {{fixed, true}, {open, true}, {rotation, true}, {shared_rotation, true}}},
    {side::y_pos, {{fixed, true}, {open, true}, {rotation, true}, {shared_rotation, true}}},
    {side::y_neg, {{fixed, true}, {open, true}, {rotation, true}, {shared_rotation, true}}},
    {side::z_pos, {{fixed, true}, {open, true}, {rotation, true}, {shared_rotation, true}}},
    {side::z_neg, {{fixed, true}, {open, true}, {rotation, true}, {shared_rotation, true}}}
    };

    friend class VoxelGraph;

    void connectConnection(enum class side s, connector_weak_ptr connector);
    void disconnectConnection(enum class side s);
    void disconnectConnection(connector_weak_ptr connector);

    const std::map<enum class side, connector_weak_ptr> &getConnections() { return connections; }

    void restrictSlotsRotation(const enum class side s, connector_weak_ptr connector);
    void restrictSlotsSharedRotation(const enum class side s);

    void releaseSlotsRotation(const enum class side s, connector_weak_ptr connector);
    void releaseSlotsSharedRotation(const enum class side s);

public:
    Voxel(frame_ptr _frame) : frame{_frame} {}
    Voxel(Frame _frame) : frame{std::make_shared<Frame>(_frame)} {}
    Voxel(glm::vec3 position, glm::quat rotation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f)) : frame{std::make_shared<Frame>(position, rotation)} {}

    frame_ptr getFrame() { return frame; }
    bool isConnectedAt(enum class side s) const { return connections.contains(s); }
    bool isConnectedAt(glm::vec3 side_direction) const { return isConnectedAt(vec_to_enum(side_direction)); }

    connector_weak_ptr getConnectorAt(enum class side s) const;
    connector_weak_ptr getConnectorAt(glm::vec3 side_direction) const { return getConnectorAt(vec_to_enum(side_direction)); };

    voxel_weak_ptr getVoxelAt(enum class side s) const;
    voxel_weak_ptr getVoxelAt(glm::vec3 side_direction) const { return getVoxelAt(vec_to_enum(side_direction)); }

    bool hasSharedRotation() const;

    bool slotCompatible(const enum class side s, const connector_type type) const;
    bool slotCompatible(const glm::vec3 side_direction, const connector_type type) const { return slotCompatible(vec_to_enum(side_direction), type); }

    void restrictSlots(const enum class side s, connector_weak_ptr connector);
    void releaseSlots(const enum class side s, const connector_type type, connector_weak_ptr connector);
};

}

#endif