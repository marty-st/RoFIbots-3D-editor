#include <gfx/vao.hpp>

VAO::VAO()
{
    glCreateVertexArrays(1, &ID);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
    ASSUMPTION(ID != 0);
}

VAO::~VAO()
{
    deleteArray();
}

void VAO::linkVBO(GLuint vbo_id, unsigned int layout_loc)
{
    ASSUMPTION(ID != 0);
    glVertexArrayVertexBuffer(ID, layout_loc, vbo_id, 0, 3 * sizeof(float));
    ASSUMPTION(glGetError() == GL_NO_ERROR);
    glEnableVertexArrayAttrib(ID, layout_loc); 
    ASSUMPTION(glGetError() == GL_NO_ERROR);
    glVertexArrayAttribFormat(ID, layout_loc, 3, GL_FLOAT, GL_FALSE, 0);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
    glVertexArrayAttribBinding(ID, layout_loc, layout_loc);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}

void VAO::bind() const
{
    ASSUMPTION(ID != 0);
    glBindVertexArray(ID);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}

void VAO::unbind() const
{
    glBindVertexArray(0);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}

void VAO::deleteArray()
{
    if (ID != 0)
    {
        glDeleteVertexArrays(1, &ID);
        ASSUMPTION(glGetError() == GL_NO_ERROR);
        ID = 0;
    }
}

void VAO::bindVertices(std::vector<float> const &vertices)
{
    _VBO_vertex = std::make_shared<VBO>();
    _VBO_vertex->sendData(vertices);
    linkVBO(_VBO_vertex->ID, 0);
}

void VAO::bindNormals(std::vector<float> const &normals)
{
    _VBO_normal = std::make_shared<VBO>();
    _VBO_normal->sendData(normals);
    linkVBO(_VBO_normal->ID, 1);
}

void VAO::bindIndices(std::vector<unsigned int> const &indices)
{
    _EBO = std::make_shared<EBO>();
    _EBO->sendData(indices);
    glVertexArrayElementBuffer(ID, _EBO->ID);
}

void VAO::bindBuffers(std::vector<float> const &vertices, 
                      std::vector<unsigned int> const &indices, 
                      std::vector<float> const &normals)
{    
    bindVertices(vertices);
    if (!indices.empty())
        bindIndices(indices);
    if (!normals.empty())
        bindNormals(normals);
}