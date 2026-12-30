#include "ShadowMapper.h"

#include<glad/glad.h>
#include<glm/glm.hpp>
#include<glm/gtc/matrix_transform.hpp>
#include<glm/gtc/type_ptr.hpp>
#include<GLFW/glfw3.h>

#include "shaderClass.h"


ShadowMapper::ShadowMapper(
    Shader& shaderProgram,
    Camera* cam,
    unsigned int width,
    unsigned int height
)
    : shaderProgram(shaderProgram),
      shadowShader(
          "resources/shaders/shadow.vert",
          "resources/shaders/shadow.frag"
      ),
      cam(cam),
      shadowWidth(width),
      shadowHeight(height)
{
    shaderProgram.Activate();
    glUniform3f(
        glGetUniformLocation(shaderProgram.ID, "lightDirection"),
        -0.5f, -1.0f, -0.3f
    );

    glUniform3f(
        glGetUniformLocation(shaderProgram.ID, "lightColor"),
        1.0f, 1.0f, 1.0f
    );


    glm::vec3 lightDirection = glm::normalize(
        glm::vec3(-0.5f, -1.0f, -0.3f)
    );

    glm::mat4 lightProjection = glm::ortho(
        -100.0f, 100.0f,
        -100.0f, 100.0f,
        1.0f, 300.0f
    );

    glm::vec3 lightTarget(0.0f);

    glm::mat4 lightView = glm::lookAt(
        lightTarget - lightDirection * 150.0f,
        lightTarget,
        glm::vec3(0.0f, 1.0f, 0.0f)
    );

    lightSpaceMatrix = lightProjection * lightView;

    glGenFramebuffers(1, &depthMapFBO);
    glGenTextures(1, &depthMap);

    glBindTexture(GL_TEXTURE_2D, depthMap);

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_DEPTH_COMPONENT,
        shadowWidth,
        shadowHeight,
        0,
        GL_DEPTH_COMPONENT,
        GL_FLOAT,
        nullptr
    );

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);

    float borderColor[] = {1.0f, 1.0f, 1.0f, 1.0f};

    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

    glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);

    glFramebufferTexture2D(
        GL_FRAMEBUFFER,
        GL_DEPTH_ATTACHMENT,
        GL_TEXTURE_2D,
        depthMap,
        0
    );

    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

ShadowMapper::~ShadowMapper()
{
    glDeleteFramebuffers(1, &depthMapFBO);
    glDeleteTextures(1, &depthMap);
}

void ShadowMapper::beginShadowPass()
{
    glViewport(0, 0, shadowWidth, shadowHeight);

    glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);

    glClear(GL_DEPTH_BUFFER_BIT);

    shadowShader.Activate();

    glUniformMatrix4fv(
        glGetUniformLocation(shadowShader.ID, "lightSpaceMatrix"),
        1,
        GL_FALSE,
        glm::value_ptr(lightSpaceMatrix)
    );
}

void ShadowMapper::endShadowPass(int screenWidth, int screenHeight)
{
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    glViewport(0, 0, screenWidth, screenHeight);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    shaderProgram.Activate();

    glUniformMatrix4fv(
        glGetUniformLocation(shaderProgram.ID, "lightSpaceMatrix"),
        1,
        GL_FALSE,
        glm::value_ptr(lightSpaceMatrix)
    );

    glUniform3fv(
            glGetUniformLocation(shaderProgram.ID, "viewPos"),
            1,
            glm::value_ptr(cam->position)
        );

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, depthMap);

    glUniform1i(
        glGetUniformLocation(shaderProgram.ID, "shadowMap"),
        1
    );
}