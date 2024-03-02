#include <filein/json_loader.hpp>

#include <filesystem>
#include <fstream>
#include <iostream>

void export_module(voxel_graph_ptr voxel_graph, const char* file_name, int id, const char* type_name)
{
    boost::json::value value;
    auto module_object = value.emplace_object();

    boost::json::array components_array;
    export_components(components_array, voxel_graph, id);
    module_object.emplace("components", components_array);

    module_object.emplace("id", id);

    boost::json::array joints_array;
    export_joints(joints_array, voxel_graph);
    module_object.emplace("joints", joints_array);

    module_object.emplace("type", std::string(type_name) == "" ? nullptr : boost::json::string(type_name));

    save_configuration(module_object, file_name);
}

void export_components(boost::json::array &components, voxel_graph_ptr &voxel_graph, int parent_id)
{
    for (auto &voxel : voxel_graph->getVoxels())
        export_voxel_component(components, voxel, parent_id); 
    for (auto &connector : voxel_graph->getConnections())
        export_connector_component(components, connector, parent_id);
}

void export_voxel_component(boost::json::array &components, const voxel_ptr &voxel, int parent_id)
{
    boost::json::object component_object;

    component_object.emplace("parent", parent_id);
    if (voxel->hasSharedRotation())
        component_object.emplace("type", "UM body");
    else
        component_object.emplace("type", "cube"); // TO DO: Nevim jak se to menuje nikde to není

    components.emplace_back(component_object);
}

void export_connector_component(boost::json::array &components, const connector_ptr &connector, int parent_id)
{
    boost::json::object component_object;

    component_object.emplace("parent", parent_id);
    auto connector_true_type = connector->getType(true);
    // auto connector_false_type = connector->getType(false);
    if (connector_true_type == rofi::connector_type::rotation && std::dynamic_pointer_cast<rofi::RotationConnector>(connector)->isHead())
        component_object.emplace("type", "UM shoe");
    else 
        return;
    // else if (connector_true_type == rofi::connector_type::rotation)


    components.emplace_back(component_object);
}

void export_joints(boost::json::array &joints, voxel_graph_ptr &voxel_graph)
{

}

void save_configuration(const boost::json::value &value, const char* file_name)
{
    std::filesystem::path modules_directory = "./data/rofi/modules";
    std::filesystem::path file_path = modules_directory / std::filesystem::path(file_name);
    file_path.replace_extension("json");

    std::ofstream out_file(file_path);

    if (!out_file.is_open())
        std::cerr << "Error opening the file: " << file_path << std::endl;
    else
    {
        out_file << value.as_object() << std::endl;
        // write_json_to_file(value, out_file, 8);
        if(out_file.fail()) 
            std::cout << "Error writing into export file" << std::endl;

        std::cout << "File created successfully: " << file_path << std::endl;       
    }
}

void write_json_to_file(const boost::json::value& value, std::ostream& out_file, int indent) {
    // Indentation for pretty printing
    const std::string indentation(indent, ' ');

    if (value.is_object()) 
    {
        out_file << "{\n";

        for (const auto &element : value.as_object()) 
        {
            out_file << indentation << "  \"" << element.key() << "\": ";
            write_json_to_file(element.value(), out_file, indent + 2);
            out_file << ",\n";
        }

        out_file << indentation << "}";
    } 
    else if (value.is_array()) 
    {
        out_file << "[\n";

        for (const auto &element : value.as_array()) 
        {
            out_file << indentation << "  ";
            write_json_to_file(element, out_file, indent + 2);
            out_file << ",\n";
        }

        out_file << indentation << "]";
    } 
    else 
    {
        out_file << value;
    }
}