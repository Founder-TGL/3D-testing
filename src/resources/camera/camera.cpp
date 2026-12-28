#include "Camera.h"
#include <iostream>
#include <glm/gtx/string_cast.hpp>


Camera::Camera(int width, int height, glm::vec3 position){
    this->width = width;
    this->height = height;
    this->position = position;
}

void Camera::Matrix(float FOVdeg, float nearPlane, float farPlane, Shader&shader, const char* uniform){
    // Initializes matrices since otherwise they will be the null matrix
    glm::mat4 view = glm::mat4(1.0f);     glm::mat4 projection = glm::mat4(1.0f);

    // Makes camera look in the right direction from the right position
    view = glm::lookAt(position, position + orientation, Up);
    // Adds perspective to the scene
    projection = glm::perspective(glm::radians(FOVdeg), (float)width / height, nearPlane, farPlane);

    // Exports the camera matrix to the Vertex Shader
    glUniformMatrix4fv(glGetUniformLocation(shader.ID, uniform), 1, GL_FALSE, glm::value_ptr(projection * view));

           
}

void Camera::moveCamera(GLFWwindow* window){
    // Handles key inputs
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        position += speed * orientation;
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        position += speed * -glm::normalize(glm::cross(orientation, Up));
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        position += speed * -orientation;
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        position += speed * glm::normalize(glm::cross(orientation, Up));
    }
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
        position += speed * Up;
    }
    if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS) {
        position += speed * -Up;
    }
}

void Camera::rotateCamera(GLFWwindow* window, double xPos, double yPos)
{
    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
    {
        if (firstClick)
        {
            lastX = xPos;
            lastY = yPos;
            firstClick = false;
        }

        double deltaX = xPos - lastX;
        double deltaY = lastY - yPos; // invert Y

        lastX = xPos;
        lastY = yPos;

        yaw   += deltaX * sensitivity;
        pitch += deltaY * sensitivity;

        // clamp pitch
        if (pitch > 89.0f) pitch = 89.0f;
        if (pitch < -89.0f) pitch = -89.0f;

        // rebuild orientation vector
        orientation.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        orientation.y = sin(glm::radians(pitch));
        orientation.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
        orientation = glm::normalize(orientation);
    }
    else
    {
        firstClick = true;
    }
}
        