#include <gfx/object.hpp>
#include <vector>

Object::Object(glm::vec3 const & position, std::vector<float> const &_vertices, std::vector<unsigned int> const &_indices) :
    positionVec{position}, vertices{_vertices}, indices{_indices} {}
