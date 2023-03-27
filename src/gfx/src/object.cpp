#include <gfx/object.hpp>
#include <vector>

Object::Object(glm::vec3 const &position, std::vector<float> const &_vertices, std::vector<unsigned int> const &_indices) :
    positionVec{position}, vertices{_vertices}, indices{_indices} 
{
    buffer_object();
}

bool Object::buffer_object()
{
    _VAO.Bind();
    _VBO.Bind();
    _EBO.Bind();
    _VBO.SendData(getVertices());
    _EBO.SendData(getIndices());
    _VAO.LinkVBO();
    // Either unbind all three or none, otherwise no cube
    // _VAO.Unbind();
    // _VBO.Unbind();
    // _EBO.Unbind();
    return true;
}
