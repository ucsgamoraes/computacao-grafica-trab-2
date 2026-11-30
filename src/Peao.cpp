#include "Peao.h"
#include "Primitivas.h"

Peao::Peao(int id, bool branca, int linha, int coluna)
    : Peca(id, branca, linha, coluna) {
    glm::vec3 cor = corBase();
    glm::vec3 detalhe = corDetalhe();
    montarBase();
    add(new Cilindro(cor), glm::vec3(0.0f, 0.43f, 0.0f), glm::vec3(0.30f, 0.40f, 0.30f));
    addDetalhe(new Cilindro(detalhe), glm::vec3(0.0f, 0.65f, 0.0f), glm::vec3(0.43f, 0.08f, 0.43f));
    add(new Esfera(cor), glm::vec3(0.0f, 0.86f, 0.0f), glm::vec3(0.40f, 0.40f, 0.40f));
}

const char* Peao::nomeTipo() const {
    return "Peao";
}
