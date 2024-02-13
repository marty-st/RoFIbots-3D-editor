#ifndef VAO_INCLUDED
#define VAO_INCLUDED

#include <gfx/vbo.hpp>
#include <gfx/ebo.hpp>
#include <osi/opengl.hpp>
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
    void bind();
    void unbind();
    void deleteArray();

    void linkVBO(GLuint vbo_id, unsigned int layout_loc);

    void bindVertices();
    void bindNormals();
    void bindIndices();

    void bindBuffers();

    std::vector<float> const &getVertices() const { return vertices; }
    void setVertices(std::vector<float> const &_vertices) { vertices = _vertices; }

    std::vector<unsigned int> const &getIndices() const { return indices; }
    void setIndices(std::vector<unsigned int> const &_indices) { indices = _indices; }

    std::vector<float> const &getNormals() const { return normals; }
    void setNormals(std::vector<float> const &_normals) { normals = _normals; }
};

#endif