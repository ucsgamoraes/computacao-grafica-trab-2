#include "Luz.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <iostream>

Luz::Luz() : indicador(glm::vec3(1.0f, 0.96f, 0.80f)) {
    cor = glm::vec3(1.0f, 0.97f, 0.90f);
    modoManual = false;
    angulo = 0.7f;
    raio = 6.2f;
    alturaFixa = 6.5f;
    posicao = glm::vec3(raio * std::cos(angulo), alturaFixa, raio * std::sin(angulo));
    indicador.scale = glm::vec3(0.45f, 0.45f, 0.45f);
    indicador.position = posicao;
}

void Luz::alternarModo() {
    modoManual = !modoManual;
    if (modoManual) {
        std::cout << "Modo de luz: MANUAL (T/G/F/H mover, R/V altura)" << std::endl;
    } else {
        // Retoma a órbita circular a partir do ângulo atual da luz, mantendo altura Y fixa.
        angulo = std::atan2(posicao.z, posicao.x);
        posicao = glm::vec3(raio * std::cos(angulo), alturaFixa, raio * std::sin(angulo));
        std::cout << "Modo de luz: ORBITA CIRCULAR (altura Y fixa)" << std::endl;
    }
}

void Luz::atualizar(GLFWwindow* window, const Camera& camera, float deltaTime) {
    float dt = deltaTime;
    if (dt > 0.1f) {
        dt = 0.1f;
    }

    if (!modoManual) {
        // Movimento circular sobre o tabuleiro com altura Y fixa.
        angulo += 0.65f * dt;
        posicao.x = raio * std::cos(angulo);
        posicao.y = alturaFixa;
        posicao.z = raio * std::sin(angulo);
    } else {
        // Movimento manual no mesmo padrão da câmera, usando T/G/F/H e R/V.
        glm::vec3 frenteCam = camera.front();
        glm::vec3 forward = glm::vec3(frenteCam.x, 0.0f, frenteCam.z);
        if (glm::length(forward) < 0.001f) {
            forward = glm::vec3(0.0f, 0.0f, 1.0f);
        } else {
            forward = glm::normalize(forward);
        }
        glm::vec3 up(0.0f, 1.0f, 0.0f);
        glm::vec3 right = glm::normalize(glm::cross(forward, up));

        int frente = glfwGetKey(window, GLFW_KEY_T) == GLFW_PRESS;
        int tras = glfwGetKey(window, GLFW_KEY_G) == GLFW_PRESS;
        int direita = glfwGetKey(window, GLFW_KEY_H) == GLFW_PRESS;
        int esquerda = glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS;

        glm::vec3 direcao = forward * (float)(frente - tras)
                          + right * (float)(direita - esquerda);
        if (glm::length(direcao) > 0.0f) {
            posicao += glm::normalize(direcao) * 5.0f * dt;
        }

        int subir = glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS;
        int descer = glfwGetKey(window, GLFW_KEY_V) == GLFW_PRESS;
        posicao.y += (subir - descer) * 5.0f * dt;
        if (posicao.y < 1.5f) {
            posicao.y = 1.5f;
        }
    }

    indicador.position = posicao;
}

glm::mat4 Luz::matrizEspacoLuz() const {
    // Projeção ortográfica cobrindo todo o tabuleiro, como no LearnOpenGL Shadow Mapping.
    const float limite = 9.5f;
    const float nearPlane = 0.5f;
    const float farPlane = 35.0f;
    glm::mat4 lightProjection = glm::ortho(-limite, limite, -limite, limite, nearPlane, farPlane);

    // Evita vetor up paralelo à direção quando a luz passa exatamente acima do centro.
    glm::vec3 up(0.0f, 1.0f, 0.0f);
    if (posicao.x * posicao.x + posicao.z * posicao.z < 0.001f) {
        up = glm::vec3(0.0f, 0.0f, 1.0f);
    }
    glm::mat4 lightView = glm::lookAt(posicao, glm::vec3(0.0f, 0.0f, 0.0f), up);
    return lightProjection * lightView;
}

void Luz::desenharIndicador(Shader& shader) const {
    indicador.draw(shader, glm::mat4(1.0f));
}
