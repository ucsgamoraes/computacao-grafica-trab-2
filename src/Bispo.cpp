#include "Bispo.h"
#include "Primitivas.h"

Bispo::Bispo(int id, bool branca, int linha, int coluna)
    : Peca(id, branca, linha, coluna) {
    glm::vec3 cor = corBase();
    glm::vec3 detalhe = corDetalhe();
    montarBase();
    add(new Cilindro(cor), glm::vec3(0.0f, 0.55f, 0.0f), glm::vec3(0.32f, 0.66f, 0.32f));
    addDetalhe(new Cilindro(detalhe), glm::vec3(0.0f, 0.93f, 0.0f), glm::vec3(0.50f, 0.10f, 0.50f));
    // Duas metades deixam um entalhe visível na mitra.
    for (int x = -1; x <= 1; x += 2) {
        add(new Prisma(cor), glm::vec3(0.12f * x, 1.18f, 0.0f), glm::vec3(0.21f, 0.44f, 0.34f));
    }
    addDetalhe(new Esfera(detalhe), glm::vec3(0.0f, 1.46f, 0.0f), glm::vec3(0.14f, 0.14f, 0.14f));
}

const char* Bispo::nomeTipo() const {
    return "Bispo";
}
