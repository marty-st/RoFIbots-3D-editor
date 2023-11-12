#ifndef VOXEL_GRAPH_INCLUDED
#define VOXEL_GRAPH_INCLUDED

#include <common/frame.hpp>
#include <rofi/connector.hpp>
#include <rofi/voxel.hpp>

#include <memory>

using frame_ptr = std::shared_ptr<Frame>;

namespace rofi
{

class Connector;
class Voxel;

using connector_ptr = std::shared_ptr<Connector>;
using connector_weak_ptr = std::weak_ptr<Connector>;
using voxel_ptr = std::shared_ptr<Voxel>;

enum class connector_type {fixed, open, rotation, shared_rotation};

class VoxelGraph
{
    std::vector<voxel_ptr> voxels;
    std::vector<connector_ptr> connections;

    connector_ptr addConnectorByType(frame_ptr frame, connector_type t);

public:
    std::vector<voxel_ptr> getVoxels() { return voxels; }
    std::vector<connector_ptr> getConnections() { return connections; }

    voxel_ptr addVoxel(frame_ptr frame);
    connector_ptr addConnector(frame_ptr frame, enum class connector_type t);

    void join(connector_ptr connector, glm::vec3 local_direction, voxel_ptr voxel);
    // void join(connector_ptr connector, voxel_ptr fst_voxel, voxel_ptr snd_voxel);

    void disjoin(glm::vec3 direction, voxel_ptr voxel);
    void disjoin(connector_ptr connector, voxel_ptr voxel);
    // void disjoin(connector_ptr connector, voxel_ptr fst_voxel, voxel_ptr snd_voxel);
};

}

#endif