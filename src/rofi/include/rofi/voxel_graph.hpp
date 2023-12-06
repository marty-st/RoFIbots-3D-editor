#ifndef VOXEL_GRAPH_INCLUDED
#define VOXEL_GRAPH_INCLUDED

#include <common/frame.hpp>
#include <rofi/connector.hpp>
#include <rofi/voxel.hpp>

#include <memory>
#include <vector>

using frame_ptr = std::shared_ptr<Frame>;

namespace rofi
{

class Connector;
class Voxel;

using connector_ptr = std::shared_ptr<Connector>;
using connector_weak_ptr = std::weak_ptr<Connector>;
using voxel_ptr = std::shared_ptr<Voxel>;

// enum class connector_type {fixed, open, rotation, shared_rotation};

class VoxelGraph
{
    std::vector<voxel_ptr> voxels;
    std::vector<connector_ptr> connections;

    void joinSingular(connector_ptr connector, enum class side s, voxel_ptr voxel);
    void disjoinSingular(connector_ptr connector, voxel_ptr voxel);
    void disjoinSingular(glm::vec3 direction, voxel_ptr voxel);
    void removeConnectorSingular(connector_ptr connector);

public:
    const std::vector<voxel_ptr> &getVoxels() const { return voxels; }
    const std::vector<connector_ptr> &getConnections() const { return connections; }

    bool contains(voxel_ptr voxel);
    bool contains(connector_ptr connector);

    bool cellAvailable(frame_ptr frame) { return cellAvailable(frame->getPosition()); }
    bool cellAvailable(Frame frame) { return cellAvailable(frame.getPosition()); }
    bool cellAvailable(glm::vec3 position);

    voxel_ptr getVoxelAtPosition(frame_ptr frame) { return getVoxelAtPosition(frame->getPosition()); }
    voxel_ptr getVoxelAtPosition(Frame frame) { return getVoxelAtPosition(frame.getPosition()); }
    voxel_ptr getVoxelAtPosition(glm::vec3 position);

    voxel_ptr addVoxel(frame_ptr frame);
    connector_ptr addConnector(frame_ptr frame, enum class connector_type t);
    connector_ptr addConnector(frame_ptr frame, enum class connector_type t, glm::vec3 rotation_axis);
    connector_ptr addConnector(frame_ptr frame, enum class connector_type t, glm::vec3 rotation_axis, glm::vec3 highlight_direction);

    void removeVoxel(voxel_ptr voxel);
    void removeConnector(connector_ptr connector);

    void removeVoxels(const std::vector<voxel_ptr> &to_remove_voxels);
    void removeConnectors(const std::vector<connector_ptr> &to_remove_connectors);

    void join(connector_ptr connector, glm::vec3 local_direction, voxel_ptr voxel);
    // void join(connector_ptr connector, voxel_ptr fst_voxel, voxel_ptr snd_voxel);

    void disjoin(connector_ptr connector, voxel_ptr voxel);
    void disjoin(glm::vec3 direction, voxel_ptr voxel); //vec jako const ref
    void disjoinAll(voxel_ptr voxel);
    void disjoinAll(connector_ptr connector);
    // void disjoin(connector_ptr connector, voxel_ptr fst_voxel, voxel_ptr snd_voxel);

    void joinImplicit();
};

// NOTE: now only by position, no rotation taken into account
enum class side in_proximity(connector_ptr connector, voxel_ptr voxel); 

}

#endif