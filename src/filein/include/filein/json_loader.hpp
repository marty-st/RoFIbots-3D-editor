#ifndef JSON_LOADER_INCLUDED
#define JSON_LOADER_INCLUDED

#include <rofi/voxel_graph.hpp>
#include <rofi/voxel.hpp>
#include <rofi/connector.hpp>

#include <boost/json.hpp>

void export_module(voxel_graph_ptr voxel_graph, const char* file_name, int id, const char* type_name);
void export_voxel_component(boost::json::array &components, int parent_id, const voxel_ptr &voxel);
void export_connector_component(boost::json::array &components, int parent_id, const connector_ptr &connector);
void save_configuration(const boost::json::value &value, const char* file_name);

#endif