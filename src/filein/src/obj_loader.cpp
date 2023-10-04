#include <filein/obj_loader.hpp>

#ifndef TINYOBJLOADER_IMPLEMENTATION
#define TINYOBJLOADER_IMPLEMENTATION
#endif
#include <tiny_obj_loader.h>

mesh_ptr load_object(std::string const& model_path)
{
    // TO DO: rework indices for normals from .obj
    tinyobj::attrib_t attrib;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> objmaterials;
    std::string warn, err;

    if (!tinyobj::LoadObj(&attrib, &shapes, &objmaterials, &warn, &err, model_path.c_str()))
        throw(std::runtime_error(warn + err));


    std::vector<unsigned int> indices;

    for(auto shape = shapes.begin(); shape < shapes.end(); ++shape)
    {
        const std::vector<tinyobj::index_t> &obj_indices = shape->mesh.indices;
        // const std::vector<int>& material_ids = shape->mesh.material_ids;

        for (auto index = 0; index < obj_indices.size(); index += 1)
        {
            indices.emplace_back(obj_indices[index].vertex_index);
        }
    }

    mesh_ptr result = std::make_shared<Mesh>(attrib.vertices, indices, attrib.normals);
    return std::move(result);
}