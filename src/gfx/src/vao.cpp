#include <gfx/vao.hpp>

#include <osi/opengl.hpp>

VAO::VAO()
{
    glGenVertexArrays(1, &ID);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
    ASSUMPTION(ID != 0);
}

VAO::~VAO()
{
    deleteArray();
}

void VAO::linkVBO(unsigned int layout_loc)
{
    ASSUMPTION(ID != 0);
    glVertexAttribPointer(layout_loc, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
    glEnableVertexAttribArray(layout_loc); 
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
    _VBO_vertex->bind();
    _VBO_vertex->sendData(vertices);
    linkVBO(0);
}

void VAO::bindNormals()
{
    _VBO_normal = std::make_shared<VBO>();
    _VBO_normal->bind();
    _VBO_normal->sendData(normals);
    linkVBO(1);
}

void VAO::bindIndices()
{
    _EBO = std::make_shared<EBO>();
    _EBO->bind();
    _EBO->sendData(indices);
}

void VAO::bindBuffers()
{    
    bindVertices();
    if (!indices.empty())
        bindIndices();
    if (!normals.empty())
        bindNormals();
}