#include <filein/json_loader.hpp>

#include <filesystem>
#include <fstream>
#include <iostream>

void export_module(voxel_graph_ptr voxel_graph, const char* file_name, int id, const char* type_name)
{
    boost::json::value value;
    auto module_object = value.emplace_object();

    auto [components_dict, _ignore] = module_object.emplace("components", boost::json::array{});

    for (auto &voxel : voxel_graph->getVoxels())
    {
        export_voxel_component(module_object.at("components").as_array(), id, voxel); 
    }
    for (auto &connector : voxel_graph->getConnections())
    {
        export_connector_component(module_object.at("components").as_array(), id, connector);
    }

    // TO DO: User selected ID:
    module_object.emplace("id", id);
    module_object.emplace("joints", boost::json::array{});
    module_object.emplace("type", std::string(type_name) == "" ? nullptr : boost::json::string(type_name));

    save_configuration(module_object, file_name);
}

void export_voxel_component(boost::json::array &components, int parent_id, const voxel_ptr &voxel)
{
    boost::json::object component_object = components.emplace_back(boost::json::object{}).as_object();

    component_object.emplace("parent", parent_id);
    if (voxel->hasSharedRotation())
        component_object.emplace("type", "UM body");
    else
        component_object.emplace("type", "cube"); // TO DO: Nevim jak se to menuje nikde to není

    std::cout << component_object << std::endl;
}

void export_connector_component(boost::json::array &components, int parent_id, const connector_ptr &connector)
{
    boost::json::object component_object = components.emplace_back(boost::json::object{}).as_object();

    component_object.emplace("parent", parent_id);
    auto connector_true_type = connector->getType(true);
    // auto connector_false_type = connector->getType(false);
    if (connector_true_type == rofi::connector_type::rotation)
        component_object.emplace("type", "UM shoe");
    // else if (connector_true_type == rofi::connector_type::rotation)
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
        if(out_file.fail()) 
            std::cout << "Error writing into export file" << std::endl;

        std::cout << "File created successfully: " << file_path << std::endl;
        
        std::cout << value.as_object() << std::endl;
    }
}