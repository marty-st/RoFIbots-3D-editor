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
    ~EBO();
    void Bind();
    void Unbind(); // Do we really need this???
    void Delete();
    void SendData(std::vector<unsigned int> const &indices); //TO DO: remove size
};


#endif