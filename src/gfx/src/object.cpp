#include <gfx/object.hpp>
#include <vector>

Object::Object(std::vector<float> const &_vertices, 
               std::vector<unsigned int> const &_indices, 
               std::vector<float> const &_normals,
               glm::vec3 _color,
               std::string _shader_type)
 : color{_color}, shader_type{_shader_type}, aabb{_vertices}
{
    _VAO->Bind();
    SendDataToVAO(_vertices, _indices, _normals);
    _VAO->BindBuffers();
}

void Object::SendDataToVAO(std::vector<float> const &_vertices, 
                       std::vector<unsigned int> const &_indices,
                       std::vector<float> const &_normals)
{
    _VAO->setVertices(_vertices);
    _VAO->setIndices(_indices);
    _VAO->setNormals(_normals);
}
