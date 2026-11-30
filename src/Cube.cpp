// Geometria adaptada de GLFW_Cubo_OO/src/Cube.cpp com normais por face.
#include "Cube.h"

namespace {
const float vertices[] = {
    // posição            // UV
    // face traseira (z = -0.5)
   -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
    0.5f, -0.5f, -0.5f,  1.0f, 1.0f,
    0.5f,  0.5f, -0.5f,  1.0f, 0.0f,
   -0.5f,  0.5f, -0.5f,  0.0f, 0.0f,
    // face frontal (z = +0.5)
   -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
    0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
    0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
   -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
    // face esquerda (x = -0.5)
   -0.5f, -0.5f, -0.5f,  1.0f, 1.0f,
   -0.5f,  0.5f, -0.5f,  1.0f, 0.0f,
   -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,
   -0.5f, -0.5f,  0.5f,  0.0f, 1.0f,
    // face direita (x = +0.5)
    0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
    0.5f,  0.5f, -0.5f,  0.0f, 0.0f,
    0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
    0.5f, -0.5f,  0.5f,  1.0f, 1.0f,
    // face superior (y = +0.5)
   -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
    0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
    0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
   -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,
    // face inferior (y = -0.5)
   -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
    0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
    0.5f, -0.5f,  0.5f,  1.0f, 1.0f,
   -0.5f, -0.5f,  0.5f,  0.0f, 1.0f
};

const float normals[][3] = {
    { 0.0f,  0.0f, -1.0f}, // traseira
    { 0.0f,  0.0f,  1.0f}, // frontal
    {-1.0f,  0.0f,  0.0f}, // esquerda
    { 1.0f,  0.0f,  0.0f}, // direita
    { 0.0f,  1.0f,  0.0f}, // superior
    { 0.0f, -1.0f,  0.0f}  // inferior
};

// Índices em sentido anti-horário vistos de fora do cubo.
const unsigned int indices[] = {
    0, 2, 1,   2, 0, 3,    // traseira
    4, 5, 6,   6, 7, 4,    // frontal
    8, 10, 9,  10, 8, 11,  // esquerda
    12, 13, 14, 14, 15, 12, // direita
    16, 18, 17, 18, 16, 19, // superior
    20, 21, 22, 22, 23, 20  // inferior
};

std::vector<float> buildVertices(glm::vec3 color) {
    std::vector<float> result;
    for (int i = 0; i < 24; ++i) {
        const float* vertex = vertices + i * 5;
        const float* normal = normals[i / 4];
        result.push_back(vertex[0]);
        result.push_back(vertex[1]);
        result.push_back(vertex[2]);
        result.push_back(color.r);
        result.push_back(color.g);
        result.push_back(color.b);
        result.push_back(vertex[3]);
        result.push_back(vertex[4]);
        result.push_back(normal[0]);
        result.push_back(normal[1]);
        result.push_back(normal[2]);
    }
    return result;
}
}

Cube::Cube(glm::vec3 color)
    : Mesh(buildVertices(color), std::vector<unsigned int>(indices, indices + 36)) {
}
