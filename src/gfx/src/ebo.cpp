#include <gfx/ebo.hpp>

EBO::EBO()
{
    glGenBuffers(1, &ID);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}

void EBO::Bind()
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ID);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}

void EBO::Unbind()
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}

void EBO::Delete()
{
    glDeleteBuffers(1, &ID);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}

void EBO::SendData(unsigned int* indices, unsigned int size)
{
    //glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ID);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, indices, GL_STATIC_DRAW);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}
