#ifndef OBJECT_INCLUDED
#define OBJECT_INCLUDED

#include <common/aabb.hpp>
#include <common/objectbase.hpp>
#include <gfx/vao.hpp>

#include <osi/opengl.hpp>
#include <utils/math.hpp>

#include <memory>
#include <string>
#include <vector>

using VAO_ptr = std::shared_ptr<VAO>;

class Mesh : public ObjectBase
{
    VAO_ptr _VAO = std::make_shared<VAO>();
    glm::vec3 color;
    std::string shader_type = "lit";
    bool selectable = true;

    int draw_mode = GL_TRIANGLES;
    AABB aabb;
    AABB custom_aabb;

    void sendDataToVAO(std::vector<float> const &_vertices, 
                       std::vector<unsigned int> const &_indices,
                       std::vector<float> const &_normals);
    

public:
    Mesh(std::vector<float> const &_vertices, 
           std::vector<unsigned int> const &_indices = {},
           std::vector<float> const &_normals = {},
           glm::vec3 _color = glm::vec3(1.0f, 0.5f, 0.31f),
           std::string _shader_type = "lit");

    VAO* getVAO() { return _VAO.get(); }

    std::vector<float> const &getVertices() const { return _VAO->getVertices(); }
    void setVertices(std::vector<float> const &_vertices) { _VAO->setVertices(_vertices); }

    std::vector<unsigned int> const &getIndices() const { return _VAO->getIndices(); }
    void setIndices(std::vector<unsigned int> const &_indices) { _VAO->setIndices(_indices); }

    std::vector<float> const &getNormals() const { return _VAO->getNormals(); }
    void setNormals(std::vector<float> const &_normals) { _VAO->setNormals(_normals); }

    std::string getShaderType() const { return shader_type; }
    void setShaderType(std::string _shader_type) { shader_type = _shader_type; }

    bool isSelectable() const { return selectable; }
    void setSelectability(bool _selectable) { selectable = _selectable; }

    glm::vec3 getColor() const { return color; }
    void setColor(glm::vec3 _color) { color = _color; }

    int getDrawMode() const { return draw_mode; }
    void setDrawMode(int _draw_mode) { draw_mode = _draw_mode; }

    const AABB &getAABB() const { return aabb; }
    const AABB &getCustomAABB() const { return custom_aabb; }
    void setCustomAABB(glm::vec3 low, glm::vec3 high);
};

#endif