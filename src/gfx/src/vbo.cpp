#include <gfx/vbo.hpp>

#include <osi/opengl.hpp>

#include <vector>

VBO::VBO()
{
    glGenBuffers(1, &ID);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
    ASSUMPTION(ID != 0);
}

VBO::~VBO()
{
    deleteBuffer();
}

void VBO::bind()
{
    ASSUMPTION(ID != 0);
    glBindBuffer(GL_ARRAY_BUFFER, ID);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}

void VBO::unbind()
{
    ASSUMPTION(ID != 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}

void VBO::deleteBuffer()
{
    if (ID != 0)
    {
        glDeleteBuffers(1, &ID);
        ASSUMPTION(glGetError() == GL_NO_ERROR);
        ID = 0;
    }
}

void VBO::sendData(std::vector<float> const &vertices)
{
    ASSUMPTION(ID != 0);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), &vertices.front(), GL_STATIC_DRAW);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}
