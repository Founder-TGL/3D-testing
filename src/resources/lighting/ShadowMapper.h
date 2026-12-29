#ifndef SHADOW_MAPPER_H
#define SHADOW_MAPPER_H

#include <glad/glad.h>
#include <glm/glm.hpp>

#include "shaderClass.h"

class ShadowMapper
{
public:
    ShadowMapper(Shader& shaderProgram,
                 unsigned int width = 2048,
                 unsigned int height = 2048);

    ~ShadowMapper();

    void beginShadowPass();
    void endShadowPass(int screenWidth, int screenHeight);

    Shader& getShadowShader() {return shadowShader;}
private:
    Shader& shaderProgram;

    Shader shadowShader;

    GLuint depthMapFBO = 0;
    GLuint depthMap = 0;

    unsigned int shadowWidth;
    unsigned int shadowHeight;

    glm::mat4 lightSpaceMatrix = glm::mat4(1.0f);
    
};

#endif