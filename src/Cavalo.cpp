#include "Cavalo.h"
#include "Primitivas.h"

Cavalo::Cavalo(int id, bool branca, int linha, int coluna)
    : Peca(id, branca, linha, coluna) {
    glm::vec3 cor = corBase();
    glm::vec3 detalhe = corDetalhe();
    montarBase();

    // Peito arredondado e pescoço curvo (sem cubos).
    add(new Esfera(cor), glm::vec3(0.0f, 0.36f, 0.04f), glm::vec3(0.46f, 0.36f, 0.50f));
    add(new Cilindro(cor), glm::vec3(0.0f, 0.56f, -0.02f), glm::vec3(0.32f, 0.42f, 0.38f), -18.0f);
    add(new Esfera(cor), glm::vec3(0.0f, 0.75f, -0.06f), glm::vec3(0.34f, 0.32f, 0.36f));
    add(new Cilindro(cor), glm::vec3(0.0f, 0.88f, 0.00f), glm::vec3(0.28f, 0.34f, 0.32f), 22.0f);

    // Cabeça, bochecha e focinho inclinado com ponta arredondada.
    add(new Esfera(cor), glm::vec3(0.0f, 1.00f, 0.06f), glm::vec3(0.32f, 0.30f, 0.36f));
    add(new Esfera(cor), glm::vec3(0.0f, 0.90f, 0.10f), glm::vec3(0.29f, 0.24f, 0.28f));
    add(new Cilindro(cor), glm::vec3(0.0f, 0.90f, 0.25f), glm::vec3(0.22f, 0.34f, 0.20f), 112.0f);
    add(new Esfera(cor), glm::vec3(0.0f, 0.83f, 0.41f), glm::vec3(0.19f, 0.17f, 0.20f));

    // Detalhe da rédea no focinho.
    addDetalhe(new Cilindro(detalhe), glm::vec3(0.0f, 0.87f, 0.32f),
               glm::vec3(0.23f, 0.05f, 0.21f), 112.0f);

    // Crina ao longo da parte de trás do pescoço.
    addDetalhe(new Prisma(detalhe), glm::vec3(0.0f, 1.13f, -0.05f),
               glm::vec3(0.10f, 0.20f, 0.18f), -25.0f);
    addDetalhe(new Prisma(detalhe), glm::vec3(0.0f, 0.95f, -0.14f),
               glm::vec3(0.11f, 0.24f, 0.18f), -70.0f);
    addDetalhe(new Prisma(detalhe), glm::vec3(0.0f, 0.74f, -0.20f),
               glm::vec3(0.12f, 0.26f, 0.18f), -95.0f);
    addDetalhe(new Prisma(detalhe), glm::vec3(0.0f, 0.53f, -0.18f),
               glm::vec3(0.12f, 0.24f, 0.18f), -110.0f);

    // Duas orelhas pontiagudas no topo da cabeça.
    for (int x = -1; x <= 1; x += 2) {
        addDetalhe(new Cone(detalhe), glm::vec3(0.095f * x, 1.19f, 0.01f),
                   glm::vec3(0.10f, 0.22f, 0.12f), 12.0f);
    }

    // Olhos contrastantes.
    glm::vec3 corOlho;
    if (branca) {
        corOlho = glm::vec3(0.08f, 0.06f, 0.05f);
    } else {
        corOlho = glm::vec3(0.92f, 0.84f, 0.68f);
    }
    for (int x = -1; x <= 1; x += 2) {
        addCor(new Esfera(corOlho), glm::vec3(0.145f * x, 1.00f, 0.15f),
               glm::vec3(0.055f, 0.055f, 0.055f));
    }
}

const char* Cavalo::nomeTipo() const {
    return "Cavalo";
}
