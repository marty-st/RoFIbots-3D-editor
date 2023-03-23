#ifndef EBO_INCLUDED
#define EBO_INCLUDED

#include <glad/glad.h>
#include <utils/assumptions.hpp>

class EBO
{
    unsigned int ID;

public:
    EBO();
    void Bind();
    void Unbind();
    void Delete();
    void SendData(unsigned int* indices, unsigned int size);
};


#endif