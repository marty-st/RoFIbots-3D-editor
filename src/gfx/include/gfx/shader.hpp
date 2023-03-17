#ifndef SHADER_INCLUDED
#define SHADER_INCLUDED

#include <glad/glad.h>
#include <string>
#include <iostream>

class Shader
{
    public: //private
    unsigned int ID;

    //constructor
    Shader(const char* vertexPath, const char* fragmentPath); //std filenamepath

    //shader activation
    void use();

    // utility uniform functions
    void setBool(const std::string &name, bool value) const;
    void setInt(const std::string &name, int value) const;
    void setFloat(const std::string &name, float value) const;

    ~Shader();

    private:
    // utility function for checking shader compilation/linking errors.
    // ------------------------------------------------------------------------
    void checkCompileErrors(unsigned int shader, std::string type);
};


#endif