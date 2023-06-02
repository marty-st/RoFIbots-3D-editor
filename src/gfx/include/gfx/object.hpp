#ifndef OBJECT_INCLUDED
#define OBJECT_INCLUDED

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>
#include <memory>
#include <utility>
#include <gfx/objectbase.hpp>
#include <gfx/vao.hpp>
#include <gfx/vbo.hpp>
#include <gfx/ebo.hpp>
#include <gfx/aabb.hpp>

using VAO_ptr = std::shared_ptr<VAO>;

class Object : public ObjectBase
{
    VAO_ptr _VAO = std::make_shared<VAO>();
    glm::vec3 color;
    std::string shader_type;
    bool selectable = true;

    int draw_mode = GL_TRIANGLES;
    AABB aabb;

    void SendDataToVAO(std::vector<float> const &_vertices, 
                       std::vector<unsigned int> const &_indices,
                       std::vector<float> const &_normals);
    

public:
    Object(std::vector<float> const &_vertices, 
           std::vector<unsigned int> const &_indices,
           std::vector<float> const &_normals = {},
           glm::vec3 _color = glm::vec3(1.0f, 0.5f, 0.31f),
           std::string _shader_type = "lit");

    VAO* getVAO() { return _VAO.get(); }

    std::vector<float> const &getVertices() const { return _VAO->getVertices(); }
    void setVertices(std::vector<float> const &new_vertices) { _VAO->setVertices(new_vertices); }

    std::vector<unsigned int> const &getIndices() const { return _VAO->getIndices(); }
    void setIndices(std::vector<unsigned int> const &new_indices) { _VAO->setIndices(new_indices); }

    std::vector<float> const &getNormals() const { return _VAO->getNormals(); }
    void setNormals(std::vector<float> const &new_normals) { _VAO->setNormals(new_normals); }

    std::string getShaderType() const { return shader_type; }
    void setShaderType(std::string new_type) { shader_type = new_type; }

    bool is_selectable() const { return selectable; }
    void setSelectability(bool _selectable) { selectable = _selectable; }

    glm::vec3 getColor() const { return color; }
    void setColor(glm::vec3 _color) { color = _color; }

    int getDrawMode() const { return draw_mode; }
    void setDrawMode(int _draw_mode) { draw_mode = _draw_mode; }

    const AABB& getAABB() { return aabb; }
};

#endif