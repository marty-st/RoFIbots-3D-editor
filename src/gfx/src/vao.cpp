#include <gfx/vao.hpp>

VAO::VAO()
{
    glGenVertexArrays(1, &ID);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
    //Bind();
}

void VAO::LinkVBO(VBO &vbo) // , unsigned int layout
{
    //vbo.Bind();
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
    glEnableVertexAttribArray(0); // layout instead of 0s at the start
    ASSUMPTION(glGetError() == GL_NO_ERROR);
    //vbo.Unbind();
}

void VAO::Bind()
{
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
    glDeleteVertexArrays(1, &ID);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}
