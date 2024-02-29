#include <filein/json_loader.hpp>

#include <filesystem>
#include <fstream>
#include <iostream>

void export_module(voxel_graph_ptr voxel_graph, const char* filename)
{
    boost::json::value value;
    auto module_object = value.emplace_object();
    auto [components_dict, _ignore] = module_object.emplace("components", boost::json::array{});

    for (auto &voxel : voxel_graph->getVoxels())
    {
        module_object.at("components").as_array().emplace_back(boost::json::string("Voxel"));
    }
    for (auto &connector : voxel_graph->getConnections())
    {
        module_object.at("components").as_array().emplace_back(boost::json::string("Connector"));
    }

    std::cout << "Module object size: " << module_object.size() << std::endl;
    std::cout << "Components size: " << module_object.at("components").as_array().size() << std::endl;
    std::cout << module_object.at("components").as_array()[0] << std::endl;


    save_configuration(module_object, filename);
}

void save_configuration(const boost::json::value &value, const char* filename)
{
    std::filesystem::path modules_directory = "./data/rofi/modules";
    std::filesystem::path filename_string = modules_directory / std::filesystem::path(filename);
    filename_string.replace_extension("json");

    std::ofstream out_file(filename_string);

    if (!out_file.is_open())
        std::cerr << "Error opening the file: " << filename_string << std::endl;
    else
    {
        out_file << value.as_object() << std::endl;
        if(out_file.fail()) 
            std::cout << "Error writing into export file" << std::endl;

        std::cout << "File created successfully: " << filename_string << std::endl;
        
        std::cout << value.as_object() << std::endl;
    }
}