#ifndef VAO_INCLUDED
#define VAO_INCLUDED

#include <glad/glad.h>
#include <gfx/vbo.hpp>
#include <utils/assumptions.hpp>

class VAO
{
    unsigned int ID;

public:
    VAO();
    VAO(const VAO &) = delete;
    VAO(VAO &&other) noexcept : ID{other.ID} { other.ID = 0; }
    VAO &operator=(const VAO &) = delete;
    VAO &operator=(VAO &&) noexcept = delete; // ????
    ~VAO();
    void Bind();
    void Unbind();
    void Delete();

    void LinkVBO(unsigned int layout_loc);
};

#endif