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
    glTexParameteri(type, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(type, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(type, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(type, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // Load image
    int width, height, channels;
    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load(image, &width, &height, &channels, 0);

    if (data)
    {
        GLenum actualFormat = GL_RGBA;

        if (channels == 3)
            actualFormat = GL_RGB;
        else if (channels == 4)
            actualFormat = GL_RGBA;
        else if (channels == 1)
            actualFormat = GL_RED;

        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        glTexImage2D(
            type,
            0,
            actualFormat,
            width,
            height,
            0,
            actualFormat,
            pixelType,
            data
        );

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
    glActiveTexture(GL_TEXTURE0);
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