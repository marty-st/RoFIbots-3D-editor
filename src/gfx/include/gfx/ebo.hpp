#ifndef EBO_INCLUDED
#define EBO_INCLUDED

#include <utils/assumptions.hpp>

#include <vector>

class EBO
{
    unsigned int ID;

public:
    EBO();
    ~EBO();

    void bind();
    void unbind();
    void deleteBuffer();
    void sendData(std::vector<unsigned int> const &indices);
};


#endif