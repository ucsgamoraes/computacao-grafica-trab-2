#include "Torre.h"
#include "Cube.h"
#include "Primitivas.h"

Torre::Torre(int id, bool branca, int linha, int coluna)
    : Peca(id, branca, linha, coluna) {
    glm::vec3 cor = corBase();
    montarBase();
    add(new Cilindro(cor), glm::vec3(0.0f, 0.49f, 0.0f), glm::vec3(0.46f, 0.54f, 0.46f));
    add(new Cilindro(cor), glm::vec3(0.0f, 0.82f, 0.0f), glm::vec3(0.65f, 0.14f, 0.65f));
    for (int x = -1; x <= 1; x += 2) {
        for (int z = -1; z <= 1; z += 2) {
            add(new Cube(cor), glm::vec3(0.21f * x, 1.00f, 0.21f * z),
                glm::vec3(0.19f, 0.24f, 0.19f));
        }
    }
}

const char* Torre::nomeTipo() const {
    return "Torre";
}
