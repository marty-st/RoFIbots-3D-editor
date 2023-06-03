#include <gfx/aabb.hpp>

AABB::AABB(std::vector<float> const &_vertices)
{
    find_LH(_vertices);
    getFullAABB();
}

void AABB::find_LH(std::vector<float> const &_vertices)
{
    LH.first = glm::vec3(_vertices[0], _vertices[1], _vertices[2]);
    LH.second = glm::vec3(_vertices[0], _vertices[1], _vertices[2]);

    for (std::size_t i = 3; i < _vertices.size() - 2; i += 3)
    {
        LH.first = glm::min(LH.first, 
                            glm::vec3(_vertices[i], 
                                      _vertices[i + 1], 
                                      _vertices[i + 2]));
        LH.second = glm::max(LH.second, 
                            glm::vec3(_vertices[i], 
                                      _vertices[i + 1], 
                                      _vertices[i + 2]));
    }
}

void AABB::getFullAABB()
{
    full_bbox[0] = LH.first;

    full_bbox[1] = glm::vec3(LH.second.x, LH.first.y, LH.first.z);
    full_bbox[2] = glm::vec3(LH.first.x, LH.second.y, LH.first.z);
    full_bbox[3] = glm::vec3(LH.first.x, LH.first.y, LH.second.z);

    full_bbox[4] = glm::vec3(LH.second.x, LH.second.y, LH.first.z);
    full_bbox[5] = glm::vec3(LH.second.x, LH.first.y, LH.second.z);
    full_bbox[6] = glm::vec3(LH.first.x, LH.second.y, LH.second.z);

    full_bbox[7] = LH.second;
}

std::vector<float> AABB::getVertices() const
{
    std::vector<float> vertices;
    vertices.reserve(24);
    for (auto &coord : full_bbox)
    {
        vertices.emplace_back(coord.x);
        vertices.emplace_back(coord.y);
        vertices.emplace_back(coord.z);
    }

    return vertices;
}

std::vector<unsigned int> AABB::getIndices() const
{
    return { 0, 1, 0, 2, 0, 3,
             7, 4, 7, 5, 7, 6,
             1, 4, 1, 5,
             2, 4, 2, 6,
             3, 5, 3, 6
            };
}

std::pair<glm::vec3, glm::vec3> AABB::getLHWorld(node_ptr node) const
{
    std::pair<glm::vec3, glm::vec3> LH_world;

    auto node_trans = node->getFrame()->getTranslationMat();
    auto node_scale = node->getFrame()->getScaleMat();

    LH_world.first = node_trans * node_scale * glm::vec4(LH.first, 1);
    LH_world.second = node_trans * node_scale * glm::vec4(LH.second, 1);

    return LH_world;
}