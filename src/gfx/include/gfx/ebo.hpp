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
    EBO(const EBO &) = delete;
    EBO(EBO &&other) noexcept : ID{other.ID} { other.ID = 0; }
    EBO &operator=(const EBO &) = delete;
    EBO &operator=(EBO &&) noexcept = delete; // ????
    ~EBO();
    void Bind();
    void Unbind();
    void Delete();
    void SendData(std::vector<unsigned int> const &indices);
};


#endif