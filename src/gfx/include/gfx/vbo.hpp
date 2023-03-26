#ifndef VBO_INCLUDED
#define VBO_INCLUDED

#include <glad/glad.h>
#include <utils/assumptions.hpp>
#include <vector>

class VBO
{
    unsigned int ID;

public:
    VBO();
    ~VBO();
    void Bind();
    void Unbind(); // Do we really need this???
    void Delete();
    void SendData(std::vector<float> const &vertices);
};


#endif