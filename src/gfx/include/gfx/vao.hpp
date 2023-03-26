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
    ~VAO();
    void Bind();
    void Unbind();
    void Delete();

    void LinkVBO(VBO &vbo); // , unsigned int layout
};

#endif