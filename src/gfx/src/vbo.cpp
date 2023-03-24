#include <gfx/vbo.hpp>
#include <vector>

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

void VBO::SendData(std::vector<float> &vertices)
{
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), &vertices.front(), GL_STATIC_DRAW);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}
