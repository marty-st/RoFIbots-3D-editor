#ifndef JSON_LOADER_INCLUDED
#define JSON_LOADER_INCLUDED

#include <rofi/voxel_graph.hpp>
#include <rofi/voxel.hpp>
#include <rofi/connector.hpp>

#include <boost/json.hpp>

void export_module(voxel_graph_ptr voxel_graph, const char* file_name, int id, const char* type_name);
void export_components(boost::json::array &components, voxel_graph_ptr &voxel_graph, int parent_id);
void export_voxel_component(boost::json::array &components, const voxel_ptr &voxel, int parent_id);
void export_connector_component(boost::json::array &components, const connector_ptr &connector, int parent_id);
void export_joints(boost::json::array &joints, voxel_graph_ptr &voxel_graph);
void save_configuration(const boost::json::value &value, const char* file_name);

void write_json_to_file(const boost::json::value& value, std::ostream& out_file, int indent = 0);

#endif