#include "Dama.h"
#include "Primitivas.h"
#include <cmath>

Dama::Dama(int id, bool branca, int linha, int coluna)
    : Peca(id, branca, linha, coluna) {
    glm::vec3 cor = corBase();
    glm::vec3 detalhe = corDetalhe();
    montarBase();
    add(new Cilindro(cor), glm::vec3(0.0f, 0.58f, 0.0f), glm::vec3(0.33f, 0.72f, 0.33f));
    addDetalhe(new Cilindro(detalhe), glm::vec3(0.0f, 1.00f, 0.0f), glm::vec3(0.56f, 0.12f, 0.56f));
    add(new Esfera(cor), glm::vec3(0.0f, 1.19f, 0.0f), glm::vec3(0.38f, 0.34f, 0.38f));
    add(new Cilindro(cor), glm::vec3(0.0f, 1.37f, 0.0f), glm::vec3(0.51f, 0.10f, 0.51f));
    for (int i = 0; i < 6; ++i) {
        const float a = (2.0f * 3.14159265358979323846f) * i / 6.0f;
        addDetalhe(new Esfera(detalhe),
                   glm::vec3(0.22f * std::cos(a), 1.50f, 0.22f * std::sin(a)),
                   glm::vec3(0.14f, 0.19f, 0.14f));
    }
    addDetalhe(new Esfera(detalhe), glm::vec3(0.0f, 1.48f, 0.0f), glm::vec3(0.18f, 0.16f, 0.18f));
}

const char* Dama::nomeTipo() const {
    return "Dama";
}
