#include <rofi/module.hpp>
namespace rofi
{
    Module::Module(voxel_graph_ptr _parts, std::string &_name, std::string &_type)
    : parts{_parts}, name{_name}, type{_type}
    {
        ASSUMPTION(!_parts->getVoxels().empty());
        node = _parts->getVoxels().front()->getNode();
    }
}
