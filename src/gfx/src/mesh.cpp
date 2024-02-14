#include <gfx/mesh.hpp>

#include <vector>

Mesh::Mesh(std::vector<float> const &_vertices, 
               std::vector<float> const &_normals,
               std::vector<unsigned int> const &_indices, 
               glm::vec3 _color,
               std::string _shader_type)
 : material{_color}, shader_type{_shader_type}, 
   aabb{_vertices}, custom_aabb{glm::vec3(-0.5f, -0.5f, 0.5f), glm::vec3(0.5f, 0.5f, 0.5f)}
{
    _VAO->bind();
    sendDataToVAO(_vertices, _normals, _indices);
    _VAO->bindBuffers(_vertices, _normals, _indices);
}

void Mesh::sendDataToVAO(std::vector<float> const &_vertices, 
                         std::vector<float> const &_normals,
                         std::vector<unsigned int> const &_indices)
{  
    _VAO->setVerticesSize(_vertices);
    _VAO->setNormalsSize(_normals);
    _VAO->setIndicesSize(_indices);
}

void Mesh::draw() const
{
    _VAO->bind();

    if (getIndicesSize() == 0)
    {
        glDrawArrays(getDrawMode(),
                     0,
                     static_cast<GLsizei>(getVerticesSize()));
        ASSUMPTION(glGetError() == GL_NO_ERROR);
        
    }
    else
    {
        glDrawElements(getDrawMode(),
                       static_cast<GLsizei>(getIndicesSize()),
                       GL_UNSIGNED_INT, 
                       0);
        ASSUMPTION(glGetError() == GL_NO_ERROR);
    }
}

void Mesh::setCustomAABB(glm::vec3 low, glm::vec3 high)
{
    custom_aabb = AABB(low, high);
}
