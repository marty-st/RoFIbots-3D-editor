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

void VAO::bind()
{
    ASSUMPTION(ID != 0);
    glBindVertexArray(ID);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}

void VAO::unbind()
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

void VAO::bindVertices()
{
    _VBO_vertex = std::make_shared<VBO>();
    _VBO_vertex->sendData(vertices);
    linkVBO(_VBO_vertex->ID, 0);
}

void VAO::bindNormals()
{
    _VBO_normal = std::make_shared<VBO>();
    _VBO_normal->sendData(normals);
    linkVBO(_VBO_normal->ID, 1);
}

void VAO::bindIndices()
{
    _EBO = std::make_shared<EBO>();
    _EBO->sendData(indices);
    glVertexArrayElementBuffer(ID, _EBO->ID);
}

void VAO::bindBuffers()
{    
    bindVertices();
    if (!indices.empty())
        bindIndices();
    if (!normals.empty())
        bindNormals();
}