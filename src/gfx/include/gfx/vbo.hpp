#ifndef VBO_INCLUDED
#define VBO_INCLUDED

#include <utils/assumptions.hpp>

#include <vector>

class VBO
{
    unsigned int ID;

public:
    VBO();
    ~VBO();
    void bind();
    void unbind();
    void deleteBuffer();
    void sendData(std::vector<float> const &vertices);
};


#endif