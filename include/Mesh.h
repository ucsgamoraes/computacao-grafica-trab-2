#ifndef MESH_H
#define MESH_H

#include "Object.h"
#include <vector>

struct MeshData {
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
};

enum MaterialMesh {
    MATERIAL_COR,
    MATERIAL_MADEIRA,
    MATERIAL_DETALHE
};

// Posição (3), cor (3), UV (2) e normal (3).
class Mesh : public Object {
public:
    Mesh(const std::vector<float>& vertices, const std::vector<unsigned int>& indices);
    explicit Mesh(const MeshData& data);
    ~Mesh();

    void draw(Shader& shader, glm::mat4 parentTransform) const;
    bool intersectRay(glm::vec3 origin, glm::vec3 direction, glm::mat4 parentTransform, float& distance) const;

    MaterialMesh material;

private:
    // O objeto é dono de recursos e não deve ser copiado.
    Mesh(const Mesh&);
    Mesh& operator=(const Mesh&);
    unsigned int VAO, VBO, EBO;
    void init(const std::vector<float>& vertices, const std::vector<unsigned int>& indices);
    GLsizei indexCount;
    glm::vec3 minimum, maximum;
};

#endif
