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
    // FTO DO: vectory do bufferu
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
    std::vector<float> normals;

    // FTO DO: shared ptr, VBO do VAO
    VAO _VAO;
    VBO _VBO_vertex;
    VBO _VBO_normal;
    EBO _EBO;

    glm::vec3 color = glm::vec3(1.0f, 0.5f, 0.31f);
    bool light = false;

    bool buffer_object();

public:
    Object(std::vector<float> const &_vertices, 
           std::vector<unsigned int> const &_indices,
           std::vector<float> const &_normals,
           glm::vec3 _color = glm::vec3(1.0f, 0.5f, 0.31f));

    std::vector<float> const &getVertices() const { return vertices; }
    void setVertices(std::vector<float> const &new_vertices) { vertices = new_vertices; }

    std::vector<unsigned int> const &getIndices() const { return indices; }
    void setIndices(std::vector<unsigned int> const &new_indices) { indices = new_indices; }

    std::vector<float> const &getNormals() const { return normals; }
    void setNormals(std::vector<float> const &new_normals) { normals = new_normals; }

    VAO &getVAO() { return _VAO; }

    bool is_lit() const { return !light; }
    void setToLight(bool b) { light = b; }

    glm::vec3 getColor() const { return color; }
    void setColor(glm::vec3 _color) { color = _color; }
};

#endif