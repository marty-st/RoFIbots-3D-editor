#include <filein/obj_loader.hpp>

#ifndef TINYOBJLOADER_IMPLEMENTATION
#define TINYOBJLOADER_IMPLEMENTATION
#endif
#include <tiny_obj_loader.h>

#include <iostream>

// mesh_ptr load_object(std::string const& model_path)
// {
//     // TO DO: rework indices for normals from .obj
//     tinyobj::attrib_t attrib;
//     std::vector<tinyobj::shape_t> shapes;
//     std::vector<tinyobj::material_t> objmaterials;
//     std::string warn, err;

//     if (!tinyobj::LoadObj(&attrib, &shapes, &objmaterials, &warn, &err, model_path.c_str()))
//         throw(std::runtime_error(warn + err));


//     std::vector<unsigned int> indices;

//     for(auto shape = shapes.begin(); shape < shapes.end(); ++shape)
//     {
//         const std::vector<tinyobj::index_t> &obj_indices = shape->mesh.indices;
//         // const std::vector<int>& material_ids = shape->mesh.material_ids;

//         for (auto index = 0; index < obj_indices.size(); index += 1)
//         {
//             indices.emplace_back(obj_indices[index].vertex_index);
//         }
//     }

//     mesh_ptr result = std::make_shared<Mesh>(attrib.vertices, indices, attrib.normals);
//     return std::move(result);
// }

mesh_ptr load_object(std::filesystem::path path) {
    const std::string extension = path.extension().generic_string();

    if (extension == ".obj") {
        tinyobj::ObjReader reader;

        if (!reader.ParseFromFile(path.generic_string())) {
            if (!reader.Error().empty()) {
                std::cerr << "TinyObjReader: " << reader.Error();
            }
        }

        if (!reader.Warning().empty()) {
            std::cout << "TinyObjReader: " << reader.Warning();
        }

        auto& attrib = reader.GetAttrib();
        auto& shapes = reader.GetShapes();
        auto& materials = reader.GetMaterials();

        // Take only the first shape found
        const tinyobj::shape_t& shape = shapes[0];

        std::vector<float> positions;
        std::vector<float> normals;
        std::vector<float> tex_coords;

        glm::vec3 min{std::numeric_limits<float>::max(), std::numeric_limits<float>::max(), std::numeric_limits<float>::max()};
        glm::vec3 max{std::numeric_limits<float>::min(), std::numeric_limits<float>::min(), std::numeric_limits<float>::min()};

        // Loop over faces(polygon)
        size_t index_offset = 0;
        for (size_t f = 0; f < shape.mesh.num_face_vertices.size(); f++) {
            // Loop over vertices in the face.
            for (size_t v = 0; v < 3; v++) {
                // Access to vertex
                tinyobj::index_t idx = shape.mesh.indices[index_offset + v];

                float vx = attrib.vertices[3 * idx.vertex_index + 0];
                float vy = attrib.vertices[3 * idx.vertex_index + 1];
                float vz = attrib.vertices[3 * idx.vertex_index + 2];

                float nx;
                float ny;
                float nz;
                if (!attrib.normals.empty()) {
                    nx = attrib.normals[3 * idx.normal_index + 0];
                    ny = attrib.normals[3 * idx.normal_index + 1];
                    nz = attrib.normals[3 * idx.normal_index + 2];
                } else {
                    nx = 0.0;
                    ny = 0.0;
                    nz = 0.0;
                }

                tinyobj::real_t tx;
                tinyobj::real_t ty;
                if (!attrib.texcoords.empty()) {
                    tx = attrib.texcoords[2 * idx.texcoord_index + 0];
                    ty = attrib.texcoords[2 * idx.texcoord_index + 1];
                } else {
                    tx = 0.0;
                    ty = 0.0;
                }

                min.x = std::min(min.x, vx);
                min.y = std::min(min.y, vy);
                min.z = std::min(min.z, vz);
                max.x = std::max(max.x, vx);
                max.y = std::max(max.y, vy);
                max.z = std::max(max.z, vz);

                positions.insert(positions.end(), {vx, vy, vz});
                normals.insert(normals.end(), {nx, ny, nz});
                tex_coords.insert(tex_coords.end(), {tx, ty});
            }
            index_offset += 3;
        }

        glm::vec3 diff = max - min;
        glm::vec3 center = min + 0.5f * diff;
        min -= center;
        max -= center;
        for (int i = 0; i < positions.size(); i += 3) {
            positions[i + 0] -= center.x;
            positions[i + 1] -= center.y;
            positions[i + 2] -= center.z;

            positions[i + 0] /= std::max(std::max(diff.x, diff.y), diff.z);
            positions[i + 1] /= std::max(std::max(diff.x, diff.y), diff.z);
            positions[i + 2] /= std::max(std::max(diff.x, diff.y), diff.z);
        }

        const int elements_per_vertex = 3 + (!normals.empty() ? 3 : 0) + (!tex_coords.empty() ? 2 : 0);

        // return std::make_shared<Mesh>(positions, std::vector<unsigned int>{}, normals);
        auto m = Mesh{positions, normals, std::vector<unsigned int>{}};
        return std::make_shared<Mesh>(m);
    }
    std::cerr << "Extension " << extension << " not supported" << std::endl;

    return std::make_shared<Mesh>(std::vector<float>{});
}