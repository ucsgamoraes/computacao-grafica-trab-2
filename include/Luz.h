#ifndef LUZ_H
#define LUZ_H

#include "Primitivas.h"
#include "Shader.h"
#include "Camera.h"
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

// Controla a fonte de luz nos dois modos pedidos no Trabalho 3:
// 1) Órbita circular sobre o tabuleiro com altura Y fixa ("aura de um anjo").
// 2) Posição controlada pelo teclado (T/G/F/H e R/V).
class Luz {
public:
    Luz();

    void alternarModo();
    void atualizar(GLFWwindow* window, const Camera& camera, float deltaTime);
    void desenharIndicador(Shader& shader) const;

    glm::vec3 getPosicao() const { return posicao; }
    glm::vec3 getCor() const { return cor; }
    glm::mat4 matrizEspacoLuz() const;
    bool ehManual() const { return modoManual; }

private:
    glm::vec3 posicao;
    glm::vec3 cor;
    bool modoManual;
    float angulo;
    float raio;
    float alturaFixa;
    Esfera indicador;
};

#endif
