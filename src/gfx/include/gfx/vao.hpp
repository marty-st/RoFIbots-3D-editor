#ifndef VAO_INCLUDED
#define VAO_INCLUDED

#include <glad/glad.h>
#include <gfx/vbo.hpp>
#include <gfx/ebo.hpp>
#include <utils/assumptions.hpp>
#include <memory>

using VBO_ptr = std::shared_ptr<VBO>;
using EBO_ptr = std::shared_ptr<EBO>;

class VAO
{
    unsigned int ID;

    std::vector<float> vertices;
    std::vector<unsigned int> indices;
    std::vector<float> normals;

    VBO_ptr _VBO_vertex = nullptr;
    VBO_ptr _VBO_normal = nullptr;
    EBO_ptr _EBO = nullptr;

public:
    VAO();
    ~VAO();
    void Bind();
    void Unbind();
    void Delete();

    void LinkVBO(unsigned int layout_loc);

    void BindVertices();
    void BindNormals();
    void BindIndices();

    void BindBuffers();

    std::vector<float> const &getVertices() const { return vertices; }
    void setVertices(std::vector<float> const &new_vertices) { vertices = new_vertices; }

    std::vector<unsigned int> const &getIndices() const { return indices; }
    void setIndices(std::vector<unsigned int> const &new_indices) { indices = new_indices; }

    std::vector<float> const &getNormals() const { return normals; }
    void setNormals(std::vector<float> const &new_normals) { normals = new_normals; }
};

#endif