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
    // vectory do bufferu
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
    std::vector<float> normals;

    //shared ptr, VBO do VAO
    VAO _VAO;
    VBO _VBO_vertex;
    VBO _VBO_normal;
    EBO _EBO;

    bool buffer_object();

public:
    Object(std::vector<float> const &_vertices, 
           std::vector<unsigned int> const &_indices,
           std::vector<float> const &_normals);

    std::vector<float> const &getVertices() const { return vertices; }
    void setVertices(std::vector<float> const &new_vertices) { vertices = new_vertices; }

    std::vector<unsigned int> const &getIndices() const { return indices; }
    void setIndices(std::vector<unsigned int> const &new_indices) { indices = new_indices; }

    std::vector<float> const &getNormals() const { return normals; }
    void setNormals(std::vector<float> const &new_normals) { normals = new_normals; }

    VAO &getVAO() { return _VAO; }
};

#endif