// Base: Câmera Virtual.pdf, slides 31–33 e 45–49.
#include "Camera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <cmath>

Camera::Camera() {
    cameraPos = glm::vec3(8.0f, 9.0f, -12.0f);
    cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
    cameraFront = glm::normalize(glm::vec3(0, 0.3f, 0) - cameraPos);
    yaw = glm::degrees(std::atan2(cameraFront.z, cameraFront.x));
    pitch = glm::degrees(std::asin(cameraFront.y));
}

glm::mat4 Camera::view() const {
    return glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
}

void Camera::viraCamera(float x, float y) {
    yaw += x;
    pitch = std::max(-89.0f, std::min(89.0f, pitch + y));
    glm::vec3 direction;
    direction.x = std::cos(glm::radians(yaw)) * std::cos(glm::radians(pitch));
    direction.y = std::sin(glm::radians(pitch));
    direction.z = std::sin(glm::radians(yaw)) * std::cos(glm::radians(pitch));
    cameraFront = glm::normalize(direction);
}

void Camera::processInput(GLFWwindow* window, float deltaTime) {
    float dt = deltaTime;
    if (dt > 0.1f) {
        dt = 0.1f;
    }

    // Cada consulta vale 1 se a tecla está pressionada, ou 0 caso contrário.
    int direita = glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS;
    int esquerda = glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS;
    int cima = glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS;
    int baixo = glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS;
    viraCamera((direita - esquerda) * 65.0f * dt,
               (cima - baixo) * 65.0f * dt);

    glm::vec3 forward = glm::normalize(glm::vec3(cameraFront.x, 0, cameraFront.z));
    glm::vec3 right = glm::normalize(glm::cross(forward, cameraUp));
    int frente = glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS;
    int tras = glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS;
    int ladoDireito = glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS;
    int ladoEsquerdo = glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS;

    glm::vec3 direction = forward * (float)(frente - tras)
                        + right * (float)(ladoDireito - ladoEsquerdo);
    if (glm::length(direction) > 0.0f) {
        cameraPos += glm::normalize(direction) * 4.0f * dt;
    }

    int subir = glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS;
    int descer = glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS;
    cameraPos.y += (subir - descer) * 4.0f * dt;
}
