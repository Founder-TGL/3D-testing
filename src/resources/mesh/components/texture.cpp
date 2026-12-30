#include "stb_image.h"

#include "Texture.h"
#include <iostream>

Texture::Texture(const char* image, GLenum texType, GLenum slot, GLenum format, GLenum pixelType, bool isSRGB)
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
        // Determine actual image format
        GLenum actualFormat;

        if (channels == 1)
            actualFormat = GL_RED;
        else if (channels == 3)
            actualFormat = GL_RGB;
        else if (channels == 4)
            actualFormat = GL_RGBA;
        else
        {
            std::cerr << "Unsupported channel count: " << channels << std::endl;
            stbi_image_free(data);
            return;
        }

        // Determine GPU internal format
        GLenum internalFormat = actualFormat;

        if (isSRGB)
        {
            if (actualFormat == GL_RGB)
                internalFormat = GL_SRGB8;
            else if (actualFormat == GL_RGBA)
                internalFormat = GL_SRGB8_ALPHA8;
        }

        glTexImage2D(
            type,
            0,
            internalFormat,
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