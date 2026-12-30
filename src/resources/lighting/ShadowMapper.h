#ifndef SHADOW_MAPPER_H
#define SHADOW_MAPPER_H

#include <glad/glad.h>
#include <glm/glm.hpp>
#include "camera/camera.h"

#include "shaderClass.h"

class ShadowMapper
{
public:
    ShadowMapper(Shader& shaderProgram,
                Camera* cam = nullptr,
                 unsigned int width = 8160,
                 unsigned int height = 8160);

    ~ShadowMapper();

    void beginShadowPass();
    void endShadowPass(int screenWidth, int screenHeight);

    Shader& getShadowShader() {return shadowShader;}
private:
    Shader& shaderProgram;

    Camera* cam;

    Shader shadowShader;

    GLuint depthMapFBO = 0;
    GLuint depthMap = 0;

    unsigned int shadowWidth;
    unsigned int shadowHeight;

    glm::mat4 lightSpaceMatrix = glm::mat4(1.0f);
    
};

#endif