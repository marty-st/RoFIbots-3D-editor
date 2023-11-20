#include <gfx/mesh.hpp>

#include <vector>

Mesh::Mesh(std::vector<float> const &_vertices, 
               std::vector<unsigned int> const &_indices, 
               std::vector<float> const &_normals,
               glm::vec3 _color,
               std::string _shader_type)
 : color{_color}, shader_type{_shader_type}, 
   aabb{_vertices}, custom_aabb{glm::vec3(-0.5f, -0.5f, 0.5f), glm::vec3(0.5f, 0.5f, 0.5f)}
{
    _VAO->bind();
    sendDataToVAO(_vertices, _indices, _normals);
    _VAO->bindBuffers();
}

void Mesh::sendDataToVAO(std::vector<float> const &_vertices, 
                       std::vector<unsigned int> const &_indices,
                       std::vector<float> const &_normals)
{
    _VAO->setVertices(_vertices);
    _VAO->setIndices(_indices);
    _VAO->setNormals(_normals);
}

void Mesh::setCustomAABB(glm::vec3 low, glm::vec3 high)
{
    custom_aabb = AABB(low, high);
}
