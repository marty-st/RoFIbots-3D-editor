#ifndef SHADER_INCLUDED
#define SHADER_INCLUDED

#include <glad/glad.h>
#include <utils/math.hpp>
#include <string>
#include <iostream>
#include <filesystem>

// NOTE: code is largely from https://github.com/JoeyDeVries/LearnOpenGL
// for now I decided not to apply naming_conventions here.

class Shader
{
    //private
    unsigned int ID;
    // utility function for checking shader compilation/linking errors.
    // ------------------------------------------------------------------------
    void checkCompileErrors(unsigned int shader, std::string const& type);

public:
    //constructor
    Shader(std::filesystem::path const& vertexPath, std::filesystem::path const& fragmentPath);

    //shader activation
    void use();

    // utility uniform functions
    void setBool(const std::string &name, bool value) const;
    void setInt(const std::string &name, int value) const;
    void setFloat(const std::string &name, float value) const;
    void setVec3(const std::string &name, const glm::vec3 &value) const;
    void setVec4(const std::string &name, const glm::vec4 &value) const;

    unsigned int getID() {return ID;} // Why do we need to expose ID???

    ~Shader();
};


#endif