#include <string>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "components/vao.h"
#include "components/vbo.h"
#include "components/ebo.h"
#include "texture.h"
#include "mesh.h"
#include "shaderClass.h"

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtc/matrix_transform.hpp>

#include<glm/glm.hpp>
#include<glm/gtc/type_ptr.hpp>
#include "shaderClass.h"

Mesh::Mesh(float* vertices, size_t vertSize, GLuint* indices, size_t indSize, Texture texture, 
    glm::vec3 position, 
    glm::vec3 orientation, 
    glm::vec3 scale)
    : vao(), 
    vbo(vertices, vertSize), 
    ebo(indices, indSize), 
    position(position), 
    orientation(orientation), 
    scale(scale) , 
    texture(texture)
{
    
    
    vao.Bind();
    vao.LinkEBO(ebo);

    vao.LinkAttrib(vbo, 0, 3, GL_FLOAT, 8 * sizeof(float), (void*)0); // Position
    vao.LinkAttrib(vbo, 1, 3, GL_FLOAT, 8 * sizeof(float), (void*)(3 * sizeof(float))); // Color
    vao.LinkAttrib(vbo, 2, 2, GL_FLOAT, 8 * sizeof(float), (void*)(6 * sizeof(float))); // TexCoord

    indexCount = static_cast<GLsizei>(indSize / sizeof(GLuint));
}

Mesh::Mesh(const std::string& objFile, Texture texture,
    glm::vec3 position,
    glm::vec3 orientation,
    glm::vec3 scale)
    : vao(),
      vbo(),
      ebo(),
      position(position),
      orientation(orientation),
      scale(scale),
      texture(texture)
{
    meshLoaderFromOBJ(objFile);
}

Mesh::~Mesh() {
    vao.Delete();
    vbo.Delete();
    ebo.Delete();
}

void Mesh::draw(Shader& shader, bool bindTextures) {
    if (bindTextures)
    {
        // Diffuse texture
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture.ID);

        glUniform1i(
            glGetUniformLocation(shader.ID, "tex0"),
            0
        );

        // Normal map
        if (normalMap)
        {
            glActiveTexture(GL_TEXTURE2);
            glBindTexture(GL_TEXTURE_2D, normalMap->ID);

            glUniform1i(
                glGetUniformLocation(shader.ID, "normalMap"),
                2
            );

            glUniform1i(
                glGetUniformLocation(shader.ID, "useNormalMap"),
                1
            );
        }
        else
        {
            glUniform1i(
                glGetUniformLocation(shader.ID, "useNormalMap"),
                0
            );
        }
    }
    // create transformations to apply to the mesh for the shader to decipher
    glm::mat4 model = glm::mat4(1.0f);

    model = glm::translate(model, position);

    model = glm::rotate(
        model,
        static_cast<float>(glfwGetTime()) * 0.15f,
        glm::vec3(0.0f, 1.0f, 0.0f)
    );

    model = glm::scale(model, scale);


    //stores the transformations that describe how to place that mesh in the world for the shader
    int modelLoc = glGetUniformLocation(shader.ID, "model");
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));


    // binds the mesh to the shader and draws it
    vao.Bind();
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
    vao.Unbind();
}

void Mesh::addTexture(Texture texture) {
    this->texture = texture;
}

void Mesh::addNormalMap(Texture& normalTexture)
{
    normalMap = &normalTexture;
}

void Mesh::meshLoaderFromOBJ(const std::string& filepath) {
    std::ifstream file(filepath); 

    std::vector<glm::vec3> temp_positions;
    std::vector<glm::vec2> temp_uvs;
    std::vector<glm::vec3> temp_normals;

    if (!file.is_open()) {
        std::cerr << "Failed to open obj file: " << filepath << std::endl;
        std::cerr << "Therefore could not load mesh" << std::endl;
        return;
    }

    struct Vertex {
        glm::vec3 pos;
        glm::vec2 uv;
        glm::vec3 normal;
        glm::vec3 tangent;
    };

    std::vector<Vertex> finalVertices;
    std::vector<unsigned int> finalIndices;

    std::string line;

    while (std::getline(file, line)) {
    line = line.substr(0, line.find('#')); // Remove comments
        std::istringstream iss(line);
        std::string type;
        iss >> type;

        if (type == "v") {
            glm::vec3 pos;
            iss >> pos.x >> pos.y >> pos.z;
            temp_positions.push_back(pos);
        } else if (type == "vt") {
            glm::vec2 uv;
            iss >> uv.x >> uv.y;
            temp_uvs.push_back(uv);
        } else if (type == "vn") {
            glm::vec3 normal;
            iss >> normal.x >> normal.y >> normal.z;
            temp_normals.push_back(normal);
        } else if (type == "f") {
            std::string vertexStr;
            for (int i = 0; i < 3; ++i) { // Assuming triangles
                iss >> vertexStr;
                std::istringstream viss(vertexStr);
                std::string indexStr;

                // Position (required)
                std::getline(viss, indexStr, '/');

                if (indexStr.empty()) {
                    continue;
                }

                int posIndex = std::stoi(indexStr) - 1;

                if (posIndex < 0 || posIndex >= static_cast<int>(temp_positions.size())) {
                    continue;
                }

                // UV (optional)
                glm::vec2 uv(0.0f);

                if (std::getline(viss, indexStr, '/') && !indexStr.empty()) {
                    int uvIndex = std::stoi(indexStr) - 1;

                    if (uvIndex >= 0 && uvIndex < temp_uvs.size()) {
                        uv = temp_uvs[uvIndex];
                    }
                }

                // Normal (optional)
                glm::vec3 normal(0.0f);

                if (std::getline(viss, indexStr, '/') && !indexStr.empty()) {
                    int normIndex = std::stoi(indexStr) - 1;

                    if (normIndex >= 0 && normIndex < temp_normals.size()) {
                        normal = temp_normals[normIndex];
                    }
                }

                Vertex vertex = {
                    temp_positions[posIndex],
                    uv,
                    normal
                };
                finalVertices.push_back(vertex);
                finalIndices.push_back(finalVertices.size() - 1); // Index of the newly added vertex
            }
        }
    }

    file.close();

    for (size_t i = 0; i + 2 < finalVertices.size(); i += 3)
    {
        Vertex& v0 = finalVertices[i];
        Vertex& v1 = finalVertices[i + 1];
        Vertex& v2 = finalVertices[i + 2];

        glm::vec3 edge1 = v1.pos - v0.pos;
        glm::vec3 edge2 = v2.pos - v0.pos;

        glm::vec2 deltaUV1 = v1.uv - v0.uv;
        glm::vec2 deltaUV2 = v2.uv - v0.uv;

        float determinant =
            deltaUV1.x * deltaUV2.y -
            deltaUV2.x * deltaUV1.y;

        if (glm::abs(determinant) < 0.000001f)
            continue;

        float f = 1.0f / determinant;

        glm::vec3 tangent = f * (
            deltaUV2.y * edge1 -
            deltaUV1.y * edge2
        );

        v0.tangent = tangent;
        v1.tangent = tangent;
        v2.tangent = tangent;
    }

        // Convert finalVertices to a flat float array for VBO
    std::vector<float> vertexData;
    for (const auto& vertex : finalVertices) {
        vertexData.push_back(vertex.pos.x);
        vertexData.push_back(vertex.pos.y);
        vertexData.push_back(vertex.pos.z);
        vertexData.push_back(1.0f); // Placeholder for color (r,g,b)
        vertexData.push_back(1.0f);
        vertexData.push_back(1.0f);
        vertexData.push_back(vertex.uv.x);
        vertexData.push_back(vertex.uv.y);
        vertexData.push_back(vertex.normal.x);
        vertexData.push_back(vertex.normal.y);
        vertexData.push_back(vertex.normal.z);
        vertexData.push_back(vertex.tangent.x);
        vertexData.push_back(vertex.tangent.y);
        vertexData.push_back(vertex.tangent.z);
    }

    vao.Bind();

    vbo.Bind();
    glBufferData(
        GL_ARRAY_BUFFER,
        vertexData.size() * sizeof(float),
        vertexData.data(),
        GL_STATIC_DRAW
    );

    ebo.Bind();
    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        finalIndices.size() * sizeof(unsigned int),
        finalIndices.data(),
        GL_STATIC_DRAW
    );

    vao.LinkAttrib(vbo, 0, 3, GL_FLOAT, 14 * sizeof(float), (void*)0);
    vao.LinkAttrib(vbo, 1, 3, GL_FLOAT, 14 * sizeof(float), (void*)(3 * sizeof(float)));
    vao.LinkAttrib(vbo, 2, 2, GL_FLOAT, 14 * sizeof(float), (void*)(6 * sizeof(float)));
    vao.LinkAttrib(vbo, 3, 3, GL_FLOAT, 14 * sizeof(float), (void*)(8 * sizeof(float)));
    vao.LinkAttrib(vbo, 4, 3, GL_FLOAT, 14 * sizeof(float), (void*)(11 * sizeof(float)));

    vao.Unbind();

    indexCount = static_cast<GLsizei>(finalIndices.size());
}