#ifndef SHADER_INCLUDED
#define SHADER_INCLUDED

#include <glad/glad.h>
#include <string>
#include <iostream>
#include <filesystem>

class Shader
{
    //private
    unsigned int ID;
    // utility function for checking shader compilation/linking errors.
    // ------------------------------------------------------------------------
    void checkCompileErrors(unsigned int shader, std::string type);

public:
    //constructor
    Shader(std::filesystem::path vertexPath, std::filesystem::path fragmentPath);

    //shader activation
    void use();

    // utility uniform functions
    void setBool(const std::string &name, bool value) const;
    void setInt(const std::string &name, int value) const;
    void setFloat(const std::string &name, float value) const;

    unsigned int getID() {return ID;}

    ~Shader();
};


#endif