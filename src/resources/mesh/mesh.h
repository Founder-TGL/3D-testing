#ifndef MESH_H
#define MESH_H

#include <string>

#include "components/vao.h"
#include "components/vbo.h"
#include "components/ebo.h"
#include "components/Texture.h"
#include "shaderClass.h"

#include<glm/glm.hpp>

class Mesh {
    private:
        VAO vao;
        VBO vbo;
        EBO ebo;   
        glm::vec3 position;
        glm::vec3 orientation;
        glm::vec3 scale;
        Texture texture;
        Texture* normalMap = nullptr;

        GLsizei indexCount = 0;

    public:
        Mesh(float* vertices, size_t vertSize, GLuint* indices, size_t indSize, Texture texture, glm::vec3 position = {0.0f, 0.0f, 0.0f}, glm::vec3 orientation = {0.0f, 0.0f, 1.0f}, glm::vec3 scale = {1.0f, 1.0f, 1.0f});
        Mesh(const std::string& objFile, Texture texture, glm::vec3 position = {0.0f, 0.0f, 0.0f}, glm::vec3 orientation = {0.0f, 0.0f, 1.0f}, glm::vec3 scale = {1.0f, 1.0f, 1.0f});
        ~Mesh();
        void draw(Shader& shader, bool bindTextures = true);

        glm::vec3 getPosition() const { return position; }
        void setPosition(const glm::vec3& pos) { position = pos; }
        glm::vec3 getOrientation() const { return orientation; }
        void setOrientation(const glm::vec3& orient) { orientation = orient; }
        glm::vec3 getScale() const { return scale; }
        void setScale(const glm::vec3& scl) { scale = scl; }
        void addTexture(Texture texture);
        void addNormalMap(Texture& normalTexture);
        void meshLoaderFromOBJ(const std::string& filepath);
};

#endif // MESH_H