#include <gfx/texture.hpp>

#include <filein/texture_loader.hpp>

texture_ptr Texture::loadTexture(const std::filesystem::path texture_file)
{
    return load_texture_2d(texture_file);
}