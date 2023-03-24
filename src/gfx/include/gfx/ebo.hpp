#ifndef EBO_INCLUDED
#define EBO_INCLUDED

#include <glad/glad.h>
#include <utils/assumptions.hpp>
#include <vector>

class EBO
{
    unsigned int ID;

public:
    EBO();
    void Bind();
    void Unbind();
    void Delete();
    void SendData(std::vector<unsigned int> &indices); //TO DO: remove size
};


#endif