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
    VBO(const VBO &) = delete;
    VBO(VBO &&other) noexcept : ID{other.ID} { other.ID = 0; }
    VBO &operator=(const VBO &) = delete;
    VBO &operator=(VBO &&) noexcept = delete; // ????
    ~VBO();
    void Bind();
    void Unbind();
    void Delete();
    void SendData(std::vector<float> const &vertices);
};


#endif