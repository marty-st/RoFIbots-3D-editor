#ifndef JSON_LOADER_INCLUDED
#define JSON_LOADER_INCLUDED

#include <rofi/voxel_graph.hpp>

#include <boost/json.hpp>

void export_module(voxel_graph_ptr voxel_graph, const char* filename);
void save_configuration(const boost::json::value &value, const char* filename);

#endif