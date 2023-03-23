#include <gfx/vbo.hpp>

VBO::VBO()
{
    glGenBuffers(1, &ID);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}

void VBO::Bind()
{
    glBindBuffer(GL_ARRAY_BUFFER, ID);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}

void VBO::Unbind()
{
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}

void VBO::Delete()
{
    glDeleteBuffers(1, &ID);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}

void VBO::SendData(float* vertices, unsigned int size)
{
    //glBindBuffer(GL_ARRAY_BUFFER, ID);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
    glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}
