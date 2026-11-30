// Triangulação simples com cálculo de vetores normais por vértice/face.
#include "Primitivas.h"
#include <cmath>

namespace {
const float PI = 3.14159265358979323846f;

void vertex(MeshData& data, glm::vec3 position, glm::vec3 color, float u, float v, glm::vec3 normal) {
    data.vertices.push_back(position.x);
    data.vertices.push_back(position.y);
    data.vertices.push_back(position.z);
    data.vertices.push_back(color.r);
    data.vertices.push_back(color.g);
    data.vertices.push_back(color.b);
    data.vertices.push_back(u);
    data.vertices.push_back(v);
    data.vertices.push_back(normal.x);
    data.vertices.push_back(normal.y);
    data.vertices.push_back(normal.z);
}

// Acrescenta os três índices de um triângulo.
void triangulo(MeshData& data, unsigned int a, unsigned int b, unsigned int c) {
    data.indices.push_back(a);
    data.indices.push_back(b);
    data.indices.push_back(c);
}

MeshData cilindro(glm::vec3 color) {
    MeshData data;
    const int segments = 24;
    // Lateral do cilindro: normal aponta radialmente para fora no plano XZ.
    for (int i = 0; i <= segments; ++i) {
        const float u = (float)i / segments;
        const float angle = (2.0f * PI) * u;
        const float nx = std::cos(angle);
        const float nz = std::sin(angle);
        const float x = 0.5f * nx;
        const float z = 0.5f * nz;
        const glm::vec3 normal(nx, 0.0f, nz);
        vertex(data, glm::vec3(x, -0.5f, z), color, u, 0.0f, normal);
        vertex(data, glm::vec3(x,  0.5f, z), color, u, 1.0f, normal);
        if (i < segments) {
            unsigned int a = (unsigned int)(2 * i);
            triangulo(data, a, a + 1, a + 2);
            triangulo(data, a + 1, a + 3, a + 2);
        }
    }
    // Tampas inferior e superior com normais verticais (0, -1, 0) e (0, 1, 0).
    for (int cap = 0; cap < 2; ++cap) {
        const float y = cap == 0 ? -0.5f : 0.5f;
        const glm::vec3 normal(0.0f, cap == 0 ? -1.0f : 1.0f, 0.0f);
        const unsigned int center = (unsigned int)(data.vertices.size() / 11);
        vertex(data, glm::vec3(0.0f, y, 0.0f), color, 0.5f, 0.5f, normal);
        for (int i = 0; i <= segments; ++i) {
            const float angle = (2.0f * PI) * i / segments;
            const float x = 0.5f * std::cos(angle);
            const float z = 0.5f * std::sin(angle);
            vertex(data, glm::vec3(x, y, z), color, x + 0.5f, z + 0.5f, normal);
            if (i < segments) {
                const unsigned int a = center + 1 + (unsigned int)i;
                if (cap == 0) {
                    triangulo(data, center, a, a + 1);
                } else {
                    triangulo(data, center, a + 1, a);
                }
            }
        }
    }
    return data;
}

MeshData esfera(glm::vec3 color) {
    MeshData data;
    const int rings = 14, segments = 24;
    for (int r = 0; r <= rings; ++r) {
        const float v = (float)r / rings;
        const float latitude = PI * v;
        for (int s = 0; s <= segments; ++s) {
            const float u = (float)s / segments;
            const float longitude = (2.0f * PI) * u;
            const glm::vec3 normal(std::sin(latitude) * std::cos(longitude),
                                   std::cos(latitude),
                                   std::sin(latitude) * std::sin(longitude));
            vertex(data, normal * 0.5f, color, u, v, normal);
            if (r < rings && s < segments) {
                const unsigned int a = (unsigned int)(r * (segments + 1) + s);
                const unsigned int b = a + segments + 1;
                triangulo(data, a, a + 1, b);
                triangulo(data, a + 1, b + 1, b);
            }
        }
    }
    return data;
}

MeshData prisma(glm::vec3 color) {
    MeshData data;
    const glm::vec3 points[] = {
        glm::vec3(-0.5f, -0.5f, -0.5f), glm::vec3(0.5f, -0.5f, -0.5f), glm::vec3(0.0f, 0.5f, -0.5f),
        glm::vec3(-0.5f, -0.5f,  0.5f), glm::vec3(0.5f, -0.5f,  0.5f), glm::vec3(0.0f, 0.5f,  0.5f)
    };
    const unsigned int faces[][3] = {
        {0, 2, 1}, {3, 4, 5}, {0, 1, 4}, {0, 4, 3},
        {1, 2, 5}, {1, 5, 4}, {2, 0, 3}, {2, 3, 5}
    };
    for (int face = 0; face < 8; ++face) {
        const glm::vec3 p0 = points[faces[face][0]];
        const glm::vec3 p1 = points[faces[face][1]];
        const glm::vec3 p2 = points[faces[face][2]];
        // Produto vetorial das arestas calcula a normal da face triangular.
        const glm::vec3 normal = glm::normalize(glm::cross(p1 - p0, p2 - p0));
        for (int corner = 0; corner < 3; ++corner) {
            const glm::vec3 p = points[faces[face][corner]];
            data.indices.push_back((unsigned int)(data.vertices.size() / 11));
            vertex(data, p, color, p.x + 0.5f, p.y + 0.5f, normal);
        }
    }
    return data;
}

MeshData cone(glm::vec3 color) {
    MeshData data;
    const int segments = 24;
    // Lateral do cone: vértice no topo (0, 0.5, 0) e base circular em y = -0.5 (raio 0.5).
    for (int i = 0; i < segments; ++i) {
        const float u0 = (float)i / segments;
        const float u1 = (float)(i + 1) / segments;
        const float a0 = (2.0f * PI) * u0;
        const float a1 = (2.0f * PI) * u1;
        const float aMid = 0.5f * (a0 + a1);

        const glm::vec3 p0(0.5f * std::cos(a0), -0.5f, 0.5f * std::sin(a0));
        const glm::vec3 p1(0.5f * std::cos(a1), -0.5f, 0.5f * std::sin(a1));
        const glm::vec3 apex(0.0f, 0.5f, 0.0f);

        // Para raio 0.5 e altura 1.0, a normal inclinada tem razão horizontal:vertical = 2:1.
        const glm::vec3 n0 = glm::normalize(glm::vec3(std::cos(a0), 0.5f, std::sin(a0)));
        const glm::vec3 n1 = glm::normalize(glm::vec3(std::cos(a1), 0.5f, std::sin(a1)));
        const glm::vec3 nApex = glm::normalize(glm::vec3(std::cos(aMid), 0.5f, std::sin(aMid)));

        const unsigned int baseIdx = (unsigned int)(data.vertices.size() / 11);
        vertex(data, p0, color, u0, 0.0f, n0);
        vertex(data, apex, color, 0.5f * (u0 + u1), 1.0f, nApex);
        vertex(data, p1, color, u1, 0.0f, n1);
        triangulo(data, baseIdx, baseIdx + 1, baseIdx + 2);
    }
    // Tampa inferior com normal (0, -1, 0).
    const unsigned int center = (unsigned int)(data.vertices.size() / 11);
    const glm::vec3 down(0.0f, -1.0f, 0.0f);
    vertex(data, glm::vec3(0.0f, -0.5f, 0.0f), color, 0.5f, 0.5f, down);
    for (int i = 0; i <= segments; ++i) {
        const float angle = (2.0f * PI) * i / segments;
        const float x = 0.5f * std::cos(angle);
        const float z = 0.5f * std::sin(angle);
        vertex(data, glm::vec3(x, -0.5f, z), color, x + 0.5f, z + 0.5f, down);
        if (i < segments) {
            const unsigned int a = center + 1 + (unsigned int)i;
            triangulo(data, center, a, a + 1);
        }
    }
    return data;
}
}

Cilindro::Cilindro(glm::vec3 color) : Mesh(cilindro(color)) {}
Esfera::Esfera(glm::vec3 color) : Mesh(esfera(color)) {}
Prisma::Prisma(glm::vec3 color) : Mesh(prisma(color)) {}
Cone::Cone(glm::vec3 color) : Mesh(cone(color)) {}
