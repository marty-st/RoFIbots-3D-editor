#ifndef OBJECT_INCLUDED
#define OBJECT_INCLUDED

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>
#include <memory>

#include <gfx/vao.hpp>
#include <gfx/vbo.hpp>
#include <gfx/ebo.hpp>

// #include <gfx/shader.hpp>
// using shader_ptr = std::shared_ptr<Shader>;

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

    glm::vec3 color;;
    std::string shader_type;
    // shader_ptr used_shader = nullptr;

    bool buffer_object();

public:
    Object(std::vector<float> const &_vertices, 
           std::vector<unsigned int> const &_indices,
           std::vector<float> const &_normals,
           glm::vec3 _color = glm::vec3(1.0f, 0.5f, 0.31f),
           std::string _shader_type = "lit");

    // void setShader;

    std::vector<float> const &getVertices() const { return vertices; }
    void setVertices(std::vector<float> const &new_vertices) { vertices = new_vertices; }

    std::vector<unsigned int> const &getIndices() const { return indices; }
    void setIndices(std::vector<unsigned int> const &new_indices) { indices = new_indices; }

    std::vector<float> const &getNormals() const { return normals; }
    void setNormals(std::vector<float> const &new_normals) { normals = new_normals; }

    VAO &getVAO() { return _VAO; }

    std::string getShaderType() const { return shader_type; }
    void setShaderType(std::string new_type) { shader_type = new_type; }

    glm::vec3 getColor() const { return color; }
    void setColor(glm::vec3 _color) { color = _color; }
};

#endif