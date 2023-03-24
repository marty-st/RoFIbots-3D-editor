#include <gfx/object.hpp>
#include <vector>

Object::Object(glm::vec3 position, std::vector<float> &_vertices, std::vector<unsigned int> &_indices) :
    positionVec{position}, vertices{_vertices}, indices{_indices} {}

glm::vec3 Object::getPosition() { return positionVec; }
void Object::setPosition(glm::vec3 new_pos) { positionVec = new_pos; }

std::vector<float>& Object::getVertices() { return vertices; }
void Object::setVertices(std::vector<float> &new_vertices) { vertices = new_vertices; }

std::vector<unsigned int>& Object::getIndices() { return indices; }
void Object::setIndices(std::vector<unsigned int> &new_indices) { indices = new_indices; }