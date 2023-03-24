#include <gfx/ebo.hpp>
#include <vector>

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

void EBO::SendData(std::vector<unsigned int> &indices)
{
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), &indices.front(), GL_STATIC_DRAW);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}
