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
using connector_weak_ptr = std::weak_ptr<Connector>;

class Voxel : public ObjectBase
{
    frame_ptr frame;
    std::map<enum class side, connector_weak_ptr> connections;

public:
    Voxel(frame_ptr _frame) : frame{_frame} {}
    Voxel(Frame _frame) : frame{std::make_shared<Frame>(_frame)} {}
    Voxel(glm::vec3 position, glm::quat rotation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f)) : frame{std::make_shared<Frame>(position, rotation)} {}

    frame_ptr getFrame() { return frame; }
    std::map<enum class side, connector_weak_ptr> getConnections() { return connections; }
    void addConnection(enum class side s, connector_weak_ptr connector);
    void removeConnection(enum class side s);
    void removeConnection(connector_weak_ptr connector);
};

}

#endif