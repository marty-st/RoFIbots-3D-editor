#include <gfx/vao.hpp>

VAO::VAO()
{
    glGenVertexArrays(1, &ID);
    Bind();
}

void VAO::LinkVBO(VBO &vbo) // , unsigned int layout
{
    vbo.Bind();
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0); // layout instead of 0s at the start
    vbo.Unbind();
}

void VAO::Bind()
{
    glBindVertexArray(ID);
}

void VAO::Unbind()
{
    glBindVertexArray(0);
}

void VAO::Delete()
{
    glDeleteVertexArrays(1, &ID);
}
