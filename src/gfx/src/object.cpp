#include <gfx/object.hpp>
#include <vector>

Object::Object(glm::vec3 position, std::vector<float> &_vertices, std::vector<unsigned int> &_indices) :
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
    _VAO.LinkVBO(_VBO);
    // Either unbind all three or none, otherwise no cube
    _VAO.Unbind();
    _VBO.Unbind();
    _EBO.Unbind();
    return true;
}

glm::vec3 Object::getPosition() { return positionVec; }
void Object::setPosition(glm::vec3 new_pos) { positionVec = new_pos; }

std::vector<float>& Object::getVertices() { return vertices; }
void Object::setVertices(std::vector<float> &new_vertices) { vertices = new_vertices; }

std::vector<unsigned int>& Object::getIndices() { return indices; }
void Object::setIndices(std::vector<unsigned int> &new_indices) { indices = new_indices; }

VAO& Object::getVAO() { return _VAO; }