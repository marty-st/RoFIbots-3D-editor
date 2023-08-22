#include <gfx/vao.hpp>

VAO::VAO()
{
    glGenVertexArrays(1, &ID);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
    ASSUMPTION(ID != 0);
}

VAO::~VAO()
{
    Delete();
}

void VAO::LinkVBO(unsigned int layout_loc)
{
    ASSUMPTION(ID != 0);
    glVertexAttribPointer(layout_loc, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
    glEnableVertexAttribArray(layout_loc); 
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}

void VAO::Bind()
{
    ASSUMPTION(ID != 0);
    glBindVertexArray(ID);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}

void VAO::Unbind()
{
    glBindVertexArray(0);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}

void VAO::Delete()
{
    if (ID != 0)
    {
        glDeleteVertexArrays(1, &ID);
        ASSUMPTION(glGetError() == GL_NO_ERROR);
        ID = 0;
    }
}

void VAO::BindVertices()
{
    _VBO_vertex = std::make_shared<VBO>();
    _VBO_vertex->Bind();
    _VBO_vertex->SendData(vertices);
    LinkVBO(0);
}

void VAO::BindNormals()
{
    _VBO_normal = std::make_shared<VBO>();
    _VBO_normal->Bind();
    _VBO_normal->SendData(normals);
    LinkVBO(1);
}

void VAO::BindIndices()
{
    _EBO = std::make_shared<EBO>();
    _EBO->bind();
    _EBO->sendData(indices);
}

void VAO::BindBuffers()
{    
    BindVertices();
    BindIndices();
    if (!normals.empty())
        BindNormals();
}