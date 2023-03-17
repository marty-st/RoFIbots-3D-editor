#ifndef EBO_INCLUDED
#define EBO_INCLUDED

#include <glad/glad.h>

class EBO
{
    unsigned int ID;
public:
    EBO(float* indices, unsigned int size);

    void Bind();
    void Unbind();
    void Delete();
};


#endif