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


int width = 1600;
int height = 1000;

GLFWwindow* createWindow(const char *windowTitle ,int width = 1600, int height = 1000);
void framebuffer_size_callback(GLFWwindow* window, int newWidth, int newHeight);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);

int main() {
    // --- Init GLFW + window ---
    GLFWwindow* mainWindow = createWindow("TestWindow", width, height);
    Shader shaderProgram("resources/shaders/default.vert", "resources/shaders/default.frag");
            
    Texture testTex("resources/textures/test.png", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGBA, GL_UNSIGNED_BYTE);
    Texture test2Tex("resources/textures/test_2.png", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGBA, GL_UNSIGNED_BYTE);
    Texture secretHoldenTex("resources/textures/Holden.jpg", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGB, GL_UNSIGNED_BYTE);
    Texture SecretlilETex("resources/textures/lil-E.png", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGBA, GL_UNSIGNED_BYTE);
    Texture ShipTextureRed("resources/textures/T_Spase_64.png", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGBA, GL_UNSIGNED_BYTE);

    Mesh ShipMesh = Mesh("resources/meshes/Battleship_01.obj", ShipTextureRed);

    shaderProgram.Activate();

    glUniform3f(
        glGetUniformLocation(shaderProgram.ID, "lightPos"),
        20.0f, 30.0f, 20.0f
    );

    glUniform3f(
        glGetUniformLocation(shaderProgram.ID, "lightColor"),
        1.0f, 1.0f, 1.0f
    );

    // Use Camera class to set the camera matrix (projection * view)
    Camera camera(width, height, glm::vec3(50.0f, 50.0f, 5.0f));
    // Ensure the camera is oriented toward the scene origin (the cube at 0,0,0)
    camera.orientation = glm::normalize(glm::vec3(0.0f, 0.0f, 0.0f) - camera.position);
    camera.yaw = glm::degrees(glm::atan(camera.orientation.z, camera.orientation.x));
    camera.pitch = glm::degrees(glm::asin(camera.orientation.y));
    // shader must be active before setting the uniform
    camera.FOVdeg = 60.0f;
    camera.Matrix(camera.FOVdeg, 0.1f, 10000.0f, shaderProgram, "camMatrix");

    glfwSetWindowUserPointer(mainWindow, &camera);
    glfwSetScrollCallback(mainWindow, scroll_callback);
    
    while (!glfwWindowShouldClose(mainWindow))  
    {
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        camera.moveCamera(mainWindow);
        double mouseX, mouseY;
        glfwGetCursorPos(mainWindow, &mouseX, &mouseY);
        camera.rotateCamera(mainWindow, mouseX, mouseY);

        //Controls -- will add a better way to do this later
        

        //testing 
        if (glfwGetKey(mainWindow, GLFW_KEY_1) == GLFW_PRESS) {
            ShipMesh.addTexture(testTex);
        }else if (glfwGetKey(mainWindow, GLFW_KEY_2) == GLFW_PRESS) {
            ShipMesh.addTexture(test2Tex);
        }else if (glfwGetKey(mainWindow, GLFW_KEY_3) == GLFW_PRESS) {
            ShipMesh.addTexture(secretHoldenTex);
        }else if (glfwGetKey(mainWindow, GLFW_KEY_4) == GLFW_PRESS) {
            ShipMesh.addTexture(SecretlilETex);
        }

        shaderProgram.Activate();
        camera.width = width;
        camera.height = height;
        // glUniform1i(glGetUniformLocation(shaderProgram.ID, "tex0"), 0);
        camera.Matrix(camera.FOVdeg, 0.1f, 10000.0f, shaderProgram, "camMatrix");

        
                // //for testing purposes
                // float t = (float)glfwGetTime();
                // float osc = glm::sin(t) + 1.2f;
                
                

                // //testting mesh transformations
                // mesh2.setPosition(glm::vec3( osc -1.0f, 0.0f, 0.0f));
                // mesh2.setOrientation(glm::vec3(0.0f, 0.0f, 1.0f));
                // mesh2.setScale(glm::vec3(1.0f, osc, 1.0f));

                // brickTex.Bind();

                ShipMesh.draw(shaderProgram);a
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
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetInputMode(window, GLFW_STICKY_KEYS, GLFW_TRUE);
    glViewport(0, 0, width, height);
    glEnable(GL_DEPTH_TEST);

    return window;
}


void framebuffer_size_callback(GLFWwindow* window, int newWidth, int newHeight)
{
    width = newWidth;
    height = newHeight;

    glViewport(0, 0, width, height);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    auto* camera = static_cast<Camera*>(glfwGetWindowUserPointer(window));
    if (camera)
        camera->scrollCamera(yoffset);
}

