#ifndef TEXTURE_CLASS_H
#define TEXTURE_CLASS_H

#include <glad/glad.h>
#include <string>

class Texture
{
public:
    GLuint ID;
    GLenum type;

    Texture(const char* image, GLenum texType, GLenum slot, GLenum format, GLenum pixelType, bool isSRGB = true);

    void Bind() const;
    void Unbind() const;
    void Delete() const;
};

#endif