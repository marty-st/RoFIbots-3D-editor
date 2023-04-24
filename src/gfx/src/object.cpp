#include <gfx/object.hpp>
#include <vector>

Object::Object(std::vector<float> const &_vertices, 
               std::vector<unsigned int> const &_indices, 
               std::vector<float> const &_normals,
               glm::vec3 _color,
               std::string _shader_type)
 : vertices{_vertices}, indices{_indices}, normals{_normals}, color{_color}, shader_type{_shader_type}
{
    buffer_object();
}

bool Object::buffer_object()
{
    _VAO.Bind();
    // Vertices
    _VBO_vertex.Bind();
    _VBO_vertex.SendData(getVertices());
    _VAO.LinkVBO(0);
    // Normals
    _VBO_normal.Bind();
    _VBO_normal.SendData(getNormals());
    _VAO.LinkVBO(1);
    // Indices
    _EBO.Bind();
    _EBO.SendData(getIndices());
    
    // _VAO.Unbind();
    // _VBO.Unbind();
    // _EBO.Unbind();
    return true;
}
