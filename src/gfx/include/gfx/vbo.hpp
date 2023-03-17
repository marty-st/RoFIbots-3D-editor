#ifndef VBO_INCLUDED
#define VBO_INCLUDED

#include <glad/glad.h>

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