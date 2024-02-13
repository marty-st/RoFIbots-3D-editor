#include <gfx/ebo.hpp>
#include <osi/opengl.hpp>

#include <vector>

EBO::EBO()
{
    glCreateBuffers(1, &ID);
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
    glNamedBufferStorage(ID, sizeof(unsigned int) * indices.size(), indices.data(), GL_DYNAMIC_STORAGE_BIT);
    ASSUMPTION(glGetError() == GL_NO_ERROR);
}
