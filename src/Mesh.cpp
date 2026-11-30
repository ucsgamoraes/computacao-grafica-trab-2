// Buffers e desenho indexado adaptados de GLFW_Cubo_OO/src/Cube.cpp.
#include "Mesh.h"
#include "Interacao.h"
#include <cmath>

Mesh::Mesh(const std::vector<float>& vertices, const std::vector<unsigned int>& indices) {
    init(vertices, indices);
}

Mesh::Mesh(const MeshData& data) {
    init(data.vertices, data.indices);
}

void Mesh::init(const std::vector<float>& vertices, const std::vector<unsigned int>& indices) {
    VAO = 0;
    VBO = 0;
    EBO = 0;
    material = MATERIAL_MADEIRA;
    indexCount = (GLsizei)indices.size();
    minimum = glm::vec3(HUGE_VALF);
    maximum = -minimum;
    for (std::size_t i = 0; i < vertices.size(); i += 11) {
        const glm::vec3 point(vertices[i], vertices[i + 1], vertices[i + 2]);
        minimum = glm::min(minimum, point);
        maximum = glm::max(maximum, point);
    }
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), (vertices.empty() ? NULL : &vertices[0]), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), (indices.empty() ? NULL : &indices[0]), GL_STATIC_DRAW);

    const GLsizei stride = 11 * sizeof(float);
    // Posição
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, NULL);
    glEnableVertexAttribArray(0);
    // Cor
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    // Coordenadas de textura
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);
    // Vetor normal da superfície
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, stride, (void*)(8 * sizeof(float)));
    glEnableVertexAttribArray(3);
    glBindVertexArray(0);
}

Mesh::~Mesh() {
    glDeleteBuffers(1, &EBO);
    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &VAO);
}

void Mesh::draw(Shader& shader, glm::mat4 parentTransform) const {
    shader.setMat4("model", modelMatrix(parentTransform));
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, NULL);
    glBindVertexArray(0);
}

bool Mesh::intersectRay(glm::vec3 origin, glm::vec3 direction, glm::mat4 parentTransform, float& distance) const {
    const glm::mat4 inverse = glm::inverse(modelMatrix(parentTransform));
    Ray local;
    local.origin = glm::vec3(inverse * glm::vec4(origin, 1));
    local.direction = glm::vec3(inverse * glm::vec4(direction, 0));
    // Não normalizar a direção local: o parâmetro permanece na escala do raio mundial.
    return intersectBox(local, minimum, maximum, distance);
}
