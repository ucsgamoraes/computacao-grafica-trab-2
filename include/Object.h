#ifndef OBJECT_H
#define OBJECT_H

#include "Shader.h"
#include <glm/gtc/matrix_transform.hpp>

// Mesmas transformações e desenho com matriz pai usados em GLFW_Cubo_OO.
class Object {
public:
    glm::vec3 position;
    glm::vec3 rotation;
    glm::vec3 scale;
    float angle;

    Object();
    virtual ~Object();
    // Vazio por padrão, como no exemplo do professor. Mesh desenha a malha;
    // Peca usa desenhar(), que recebe os dois shaders.
    virtual void draw(Shader&, glm::mat4) const {}
    glm::mat4 modelMatrix(glm::mat4 parentTransform = glm::mat4(1.0f)) const;
};

#endif
