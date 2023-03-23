#ifndef VBO_INCLUDED
#define VBO_INCLUDED

#include <glad/glad.h>
#include <utils/assumptions.hpp>

class VBO
{
    unsigned int ID;

public:
    VBO();
    void Bind();
    void Unbind();
    void Delete();
    void SendData(float* vertices, unsigned int size);
};


#endif