#include <gfx/ebo.hpp>
#include <osi/opengl.hpp>

#include <vector>

EBO::EBO()
{
    glGenBuffers(1, &ID);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
    ASSUMPTION(ID != 0);
}

EBO::~EBO()
{
    deleteBuffer();
}

void EBO::bind()
{
    ASSUMPTION(ID != 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ID);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}

void EBO::unbind()
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}

void EBO::deleteBuffer()
{
    if (ID != 0)
    {
        glDeleteBuffers(1, &ID);
        ASSUMPTION(glGetError() == GL_NO_ERROR);
        ID = 0;
    }
}

void EBO::sendData(std::vector<unsigned int> const &indices)
{
    ASSUMPTION(ID != 0);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), &indices.front(), GL_STATIC_DRAW);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}
