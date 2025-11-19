#include<iostream>
#include<glad/glad.h>
#include<glm/glm.hpp>
#include<glm/gtc/matrix_transform.hpp>
#include<glm/gtc/type_ptr.hpp>
#include<GLFW/glfw3.h>
#include<filesystem>
#include<iostream>
#include<string>
#include<resources/mesh/components/VAO.h>
#include<resources/mesh/components/VBO.h>
#include<resources/mesh/components/EBO.h>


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
                // positions          // colors           // tex coords
                -0.5f,-0.5f,-0.5f,   1.0f,0.0f,0.0f,    0.0f,0.0f,
                 0.5f,-0.5f,-0.5f,   0.0f,1.0f,0.0f,    1.0f,0.0f,
                 0.5f, 0.5f,-0.5f,   0.0f,0.0f,1.0f,    1.0f,1.0f,
                -0.5f, 0.5f,-0.5f,   1.0f,1.0f,0.0f,    0.0f,1.0f,
                -0.5f,-0.5f, 0.5f,   1.0f,0.0f,1.0f,    0.0f,0.0f,
                 0.5f,-0.5f, 0.5f,   0.0f,1.0f,1.0f,    1.0f,0.0f,
                 0.5f, 0.5f, 0.5f,   1.0f,1.0f,1.0f,    1.0f,1.0f,
                -0.5f, 0.5f, 0.5f,   0.2f,0.3f,0.8f,    0.0f,1.0f
            };

            unsigned int indices[] = {
                0,1,2, 2,3,0,
                4,5,6, 6,7,4,
                0,1,5, 5,4,0,
                2,3,7, 7,6,2,
                0,3,7, 7,4,0,
                1,2,6, 6,5,1
            };

            VAO v;
            VBO b = VBO(vertices, sizeof(vertices));
            EBO e = EBO(indices, sizeof(indices));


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

                // Update model matrix (rotate over time) and upload
                float t = (float)glfwGetTime();
                glm::mat4 model = glm::mat4(1.0f);
                model = glm::rotate(model, t, glm::vec3(0.5f, 1.0f, 0.0f));
                glUniformMatrix4fv(glGetUniformLocation(shaderProgram.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));

                v.Bind();
                glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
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


