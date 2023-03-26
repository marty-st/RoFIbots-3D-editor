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
    Object(glm::vec3 position, std::vector<float> &_vertices, std::vector<unsigned int> &_indices);

    glm::vec3 getPosition(); 
    void setPosition(glm::vec3 new_pos);

    std::vector<float>& getVertices();
    void setVertices(std::vector<float> &vertices);

    std::vector<unsigned int>& getIndices();
    void setIndices(std::vector<unsigned int> &indices);

    VAO& getVAO();
};

#endif