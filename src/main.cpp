#include<glad/glad.h>
#include<glm/glm.hpp>
#include<glm/gtc/matrix_transform.hpp>
#include<glm/gtc/type_ptr.hpp>
#include<GLFW/glfw3.h>

#include<iostream>
#include<filesystem>
#include<iostream>
#include<string>

#include<resources/mesh/components/VAO.h>
#include<resources/mesh/components/VBO.h>
#include<resources/mesh/components/EBO.h>
#include<resources/mesh/components/Texture.h>
#include "resources/mesh/mesh.h"


#include <math.h>
#include "shaderClass.h"
#include "resources/camera/Camera.h"


const static int width = 1600;
const static int height = 1000;

GLFWwindow* createWindow(const char *windowTitle ,int width = 1600, int height = 1000);


int main() {
    // --- Init GLFW + window ---
    GLFWwindow* mainWindow = createWindow("TestWindow", width, height);
    Shader shaderProgram("resources/shaders/default.vert", "resources/shaders/default.frag");
            // Create a 3D cube (position (x,y,z), color (r,g,b), texCoord (u,v))
    float vertices[] = {
        // Front face
        -0.5f,-0.5f, 0.5f,   1,0,0,   0,0,
        0.5f,-0.5f, 0.5f,   0,1,0,   1,0,
        0.5f, 0.5f, 0.5f,   0,0,1,   1,1,
        -0.5f, 0.5f, 0.5f,   1,1,0,   0,1,

        // Back face
        -0.5f,-0.5f,-0.5f,   1,0,1,   1,0,
        0.5f,-0.5f,-0.5f,   0,1,1,   0,0,
        0.5f, 0.5f,-0.5f,   1,1,1,   0,1,
        -0.5f, 0.5f,-0.5f,   0.2,0.3,0.8, 1,1,

        // Left face
        -0.5f,-0.5f,-0.5f,   1,0,0,   0,0,
        -0.5f,-0.5f, 0.5f,   0,1,0,   1,0,
        -0.5f, 0.5f, 0.5f,   0,0,1,   1,1,
        -0.5f, 0.5f,-0.5f,   1,1,0,   0,1,

        // Right face
        0.5f,-0.5f,-0.5f,   1,0,1,   1,0,
        0.5f,-0.5f, 0.5f,   0,1,1,   0,0,
        0.5f, 0.5f, 0.5f,   1,1,1,   0,1,
        0.5f, 0.5f,-0.5f,   0.2,0.3,0.8, 1,1,

        // Top face
        -0.5f, 0.5f, 0.5f,   1,0,0,   0,1,
        0.5f, 0.5f, 0.5f,   0,1,0,   1,1,
        0.5f, 0.5f,-0.5f,   0,0,1,   1,0,
        -0.5f, 0.5f,-0.5f,   1,1,0,   0,0,

        // Bottom face
        -0.5f,-0.5f, 0.5f,   1,0,1,   0,0,
        0.5f,-0.5f, 0.5f,   0,1,1,   1,0,
        0.5f,-0.5f,-0.5f,   1,1,1,   1,1,
        -0.5f,-0.5f,-0.5f,   0.2,0.3,0.8, 0,1
    };

    GLuint indices[] = {
        0,1,2, 2,3,0,       // front
        4,5,6, 6,7,4,       // back
        8,9,10, 10,11,8,    // left
        12,13,14, 14,15,12, // right
        16,17,18, 18,19,16, // top
        20,21,22, 22,23,20  // bottom
    };

            Texture testTex("resources/textures/test.png", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGBA, GL_UNSIGNED_BYTE);
            Texture test2Tex("resources/textures/test_2.png", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGBA, GL_UNSIGNED_BYTE);
            Texture secretHoldenTex("resources/textures/Holden.jpg", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGB, GL_UNSIGNED_BYTE);
            Texture SecretlilETex("resources/textures/lil-E.png", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGBA, GL_UNSIGNED_BYTE);


            VAO v;
            VBO b = VBO(vertices, sizeof(vertices));
            EBO e = EBO(indices, sizeof(indices));

            Mesh mesh = Mesh(vertices, sizeof(vertices), indices, sizeof(indices), testTex);
            Mesh mesh2 = Mesh("resources/meshes/Battleship_01.obj", testTex);
            

            v.Bind();
            v.LinkEBO(e);


            v.LinkAttrib(b, 0, 3, GL_FLOAT, 8 * sizeof(float), (void*)0); // Position
            v.LinkAttrib(b, 1, 3, GL_FLOAT, 8 * sizeof(float), (void*)(3 * sizeof(float))); // Color
            v.LinkAttrib(b, 2, 2, GL_FLOAT, 8 * sizeof(float), (void*)(6 * sizeof(float))); // TexCoord

            shaderProgram.Activate();

            // Use Camera class to set the camera matrix (projection * view)
            Camera camera(width, height, glm::vec3(2.0f, 2.0f, 2.0f));
            // Ensure the camera is oriented toward the scene origin (the cube at 0,0,0)
            camera.orientation = glm::normalize(glm::vec3(0.0f, 0.0f, 0.0f) - camera.position);
            // shader must be active before setting the uniform
            camera.Matrix(45.0f, 0.1f, 100.0f, shaderProgram, "camMatrix");



    while (!glfwWindowShouldClose(mainWindow))  
    {
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        camera.moveCamera(mainWindow);

        double mouseX, mouseY;
        glfwGetCursorPos(mainWindow, &mouseX, &mouseY);
        camera.rotateCamera(mainWindow, mouseX, mouseY);

        if (glfwGetKey(mainWindow, GLFW_KEY_1) == GLFW_PRESS) {
            mesh2.addTexture(testTex);
        }else if (glfwGetKey(mainWindow, GLFW_KEY_2) == GLFW_PRESS) {
            mesh2.addTexture(test2Tex);
        }else if (glfwGetKey(mainWindow, GLFW_KEY_3) == GLFW_PRESS) {
            mesh2.addTexture(secretHoldenTex);
        }else if (glfwGetKey(mainWindow, GLFW_KEY_4) == GLFW_PRESS) {
            mesh2.addTexture(SecretlilETex);
        }

        shaderProgram.Activate();
        // glUniform1i(glGetUniformLocation(shaderProgram.ID, "tex0"), 0);
        camera.Matrix(45.0f, 0.1f, 100.0f, shaderProgram, "camMatrix");

        
                //for testing purposes
                float t = (float)glfwGetTime();
                float osc = glm::sin(t) + 1.2f;
                
                

                //testting mesh transformations
                mesh2.setPosition(glm::vec3( osc -1.0f, 0.0f, 0.0f));
                mesh2.setOrientation(glm::vec3(0.0f, 0.0f, 1.0f));
                mesh2.setScale(glm::vec3(1.0f, osc, 1.0f));

                // brickTex.Bind();

                mesh2.draw(shaderProgram);
        glfwSwapBuffers(mainWindow);
        glfwPollEvents();
    }           
    glfwTerminate();
    return 0;
}   


GLFWwindow* createWindow(const char *windowTitle ,int width, int height) {
    // --- Init GLFW + window ---
    if (!glfwInit()) return nullptr;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    GLFWwindow* window = glfwCreateWindow(width, height, windowTitle, NULL, NULL);
    if (!window) {
        std::cerr << "Failed to create window\n";
        glfwTerminate();
        return nullptr;
    }
    glfwMakeContextCurrent(window);
    gladLoadGL();
    glfwSetInputMode(window, GLFW_STICKY_KEYS, GLFW_TRUE);
    glViewport(0, 0, width, height);
    glEnable(GL_DEPTH_TEST);

    return window;
}


