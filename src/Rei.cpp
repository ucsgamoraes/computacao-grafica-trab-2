#include "Rei.h"
#include "Cube.h"
#include "Primitivas.h"

Rei::Rei(int id, bool branca, int linha, int coluna)
    : Peca(id, branca, linha, coluna) {
    glm::vec3 cor = corBase();
    glm::vec3 detalhe = corDetalhe();
    montarBase();
    add(new Cilindro(cor), glm::vec3(0.0f, 0.62f, 0.0f), glm::vec3(0.39f, 0.80f, 0.39f));
    addDetalhe(new Cilindro(detalhe), glm::vec3(0.0f, 1.08f, 0.0f), glm::vec3(0.56f, 0.12f, 0.56f));
    add(new Esfera(cor), glm::vec3(0.0f, 1.29f, 0.0f), glm::vec3(0.40f, 0.34f, 0.40f));
    addDetalhe(new Cube(detalhe), glm::vec3(0.0f, 1.65f, 0.0f), glm::vec3(0.12f, 0.40f, 0.12f));
    addDetalhe(new Cube(detalhe), glm::vec3(0.0f, 1.72f, 0.0f), glm::vec3(0.40f, 0.12f, 0.12f));
}

const char* Rei::nomeTipo() const {
    return "Rei";
}
