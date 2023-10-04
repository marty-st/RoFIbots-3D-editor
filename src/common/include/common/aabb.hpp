#ifndef AABB_INCLUDED
#define AABB_INCLUDED

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>
#include <array>
#include <utility>
#include <memory>
#include <common/node.hpp>

using node_ptr = std::shared_ptr<Node>;

class AABB
{
    std::pair<glm::vec3, glm::vec3> LH;
    std::array<glm::vec3, 8> full_bbox;

    void findLH(std::vector<float> const &vertices);
    void getFullAABB();

public:
    AABB(std::vector<float> const &vertices);
    std::pair<glm::vec3, glm::vec3> const &getLH() const { return LH; }
    std::vector<float> getVertices() const;
    std::vector<unsigned int> getIndices() const;
    std::pair<glm::vec3, glm::vec3> getLHWorld(node_ptr node) const;
};

#endif