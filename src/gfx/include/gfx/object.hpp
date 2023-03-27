#ifndef OBJECT_INCLUDED
#define OBJECT_INCLUDED

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>

#include <gfx/vao.hpp>
#include <gfx/vbo.hpp>
#include <gfx/ebo.hpp>

class Object
{
    glm::vec3 positionVec = { 0.0f, 0.0f, 0.0f };
    std::vector<float> vertices;
    std::vector<unsigned int> indices;

    VAO _VAO;
    VBO _VBO;
    EBO _EBO;

    bool buffer_object();

public:
    Object(glm::vec3 const &position, 
           std::vector<float> const &_vertices, 
           std::vector<unsigned int> const &_indices);

    glm::vec3 const &getPosition() const { return positionVec; }
    void setPosition(glm::vec3 const &new_pos) { positionVec = new_pos; }

    std::vector<float> const &getVertices() const { return vertices; }
    void setVertices(std::vector<float> const &new_vertices) { vertices = new_vertices; }

    std::vector<unsigned int> const &getIndices() const { return indices; }
    void setIndices(std::vector<unsigned int> const &new_indices) { indices = new_indices; }

    VAO &getVAO() { return _VAO; }
};

#endif