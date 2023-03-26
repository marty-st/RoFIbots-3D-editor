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

void VAO::LinkVBO(VBO &vbo) // , unsigned int layout
{
    // The parameter 'vbo' is not used !!!!!!!!!

    ASSUMPTION(ID != 0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
    glEnableVertexAttribArray(0); // layout instead of 0s at the start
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
