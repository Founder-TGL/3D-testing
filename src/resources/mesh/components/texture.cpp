#include "stb_image.h"

#include "Texture.h"
#include <iostream>

Texture::Texture(const char* image, GLenum texType, GLenum slot, GLenum format, GLenum pixelType)
{
    type = texType;

    // Generate texture
    glGenTextures(1, &ID);
    glActiveTexture(slot);
    glBindTexture(type, ID);

    // Texture parameters
    glTexParameteri(type, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(type, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(type, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(type, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // Load image
    int width, height, channels;
    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load(image, &width, &height, &channels, 0);

    if (data)
    {
        glTexImage2D(type, 0, format, width, height, 0, format, pixelType, data);
        glGenerateMipmap(type);
    }
    else
    {
        std::cout << "Failed to load texture: " << image << std::endl;
    }

    stbi_image_free(data);
}

void Texture::Bind() const
{
    glBindTexture(type, ID);
}

void Texture::Unbind() const
{
    glBindTexture(type, 0);
}

void Texture::Delete() const
{
    glDeleteTextures(1, &ID);
}