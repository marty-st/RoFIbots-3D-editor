#ifndef JSON_LOADER_INCLUDED
#define JSON_LOADER_INCLUDED

#include <rofi/voxel_graph.hpp>
#include <rofi/voxel.hpp>
#include <rofi/connector.hpp>

#include <boost/json.hpp>

void export_module(voxel_graph_ptr voxel_graph, const char* file_name, int id, const char* type_name);

void export_components(boost::json::array &components, voxel_graph_ptr &voxel_graph, int parent_id,
                       std::map<voxel_ptr, std::size_t> &voxel_index, std::map<connector_ptr, std::size_t> &connector_index);
bool export_component_voxel(boost::json::array &components, const voxel_ptr &voxel, int parent_id);
bool export_component_connector(boost::json::array &components, const connector_ptr &connector, int parent_id);

void export_joints(boost::json::array &joints, voxel_graph_ptr &voxel_graph,
                   const std::map<voxel_ptr, std::size_t> &voxel_index, const std::map<connector_ptr, std::size_t> &connector_index);
void export_joints_rotation(boost::json::array &joints, const std::vector<voxel_ptr> &voxels,
                   const std::map<voxel_ptr, std::size_t> &voxel_index, const std::map<connector_ptr, std::size_t> &connector_index); 
void export_joints_shared_rotation(boost::json::array &joints, const std::vector<voxel_ptr> &voxels,
                   const std::map<voxel_ptr, std::size_t> &voxel_index);
void export_joints_fixed_open(boost::json::array &joints, voxel_graph_ptr &voxel_graph,
                   const std::map<voxel_ptr, std::size_t> &voxel_index, const std::map<connector_ptr, std::size_t> &connector_index);

void export_joint(boost::json::object &array_element, const connector_ptr &connector, rofi::connector_type expected_type);
void export_joint_axis(boost::json::object &joint, const connector_ptr &connector, rofi::connector_type expected_type);
void export_joint_limits(boost::json::object &joint, const connector_ptr &connector, rofi::connector_type expected_type);
void export_joint_modulo(boost::json::object &joint, const connector_ptr &connector, rofi::connector_type expected_type);
void export_joint_positions(boost::json::object &joint, const connector_ptr &connector, rofi::connector_type expected_type);
void export_joint_transform_matrix(boost::json::object &joint, const connector_ptr &connector, rofi::connector_type expected_type);
boost::json::array get_STD_matrix(const connector_ptr &connector, bool &is_identity);
boost::json::array get_shared_rotation_postMatrix(const connector_ptr &connector);
void export_joint_type(boost::json::object &joint, const connector_ptr &connector, rofi::connector_type expected_type);

void save_configuration(const boost::json::value &value, const char* file_name);
void pretty_print( std::ostream& os, boost::json::value const& jv, std::string* indent = nullptr );

#endif