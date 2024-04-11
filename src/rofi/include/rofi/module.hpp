#ifndef MODULE_INCLUDED
#define MODULE_INCLUDED

#include <common/node.hpp>
#include <rofi/voxel_graph.hpp>

#include <memory>
#include <string>

namespace rofi
{

class Module
{
    node_ptr node;
    voxel_graph_ptr parts;
    
    std::string name;
    std::string type;

    void makeNodeTree();

public:
    // Module(node_ptr _node, voxel_graph_ptr _parts, std::string &_name, std::string &_type) : node{_node}, parts{_parts}, name{_name}, type{_type} {}
    /* Automatically selects node from the first part in voxels */
    Module(voxel_graph_ptr _parts, std::string &_name, std::string &_type);

    node_ptr getNode() const { return node; }
    voxel_graph_ptr getParts() const { return parts; }

    const std::string &getName() const { return name; }
    const std::string &getType() const { return type; }
};

}

using module_ptr = std::shared_ptr<rofi::Module>;

#endif