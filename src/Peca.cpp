#include "Peca.h"
#include "Bispo.h"
#include "Cavalo.h"
#include "Dama.h"
#include "Peao.h"
#include "Primitivas.h"
#include "Rei.h"
#include "Tabuleiro.h"
#include "Torre.h"
#include <cmath>

Peca::Peca(int id, bool branca, int linha, int coluna) {
    this->id = id;
    this->branca = branca;
    this->linha = linha;
    this->coluna = coluna;
    mover(linha, coluna);
    angle = 0.0f;
    if (!branca) {
        angle = 180.0f;
    }
}

Peca::~Peca() {
    // Cada parte foi criada com new e pertence somente a esta peça.
    for (std::size_t i = 0; i < parts.size(); i++) {
        delete parts[i];
    }
}

glm::vec3 Peca::corBase() const {
    if (branca) {
        return glm::vec3(0.92f, 0.85f, 0.72f);
    }
    return glm::vec3(0.36f, 0.22f, 0.14f);
}

void Peca::montarBase() {
    glm::vec3 cor = corBase();
    add(new Cilindro(cor), glm::vec3(0.0f, 0.06f, 0.0f), glm::vec3(0.72f, 0.12f, 0.72f));
    add(new Cilindro(cor), glm::vec3(0.0f, 0.17f, 0.0f), glm::vec3(0.58f, 0.10f, 0.58f));
}

void Peca::add(Mesh* part, glm::vec3 position, glm::vec3 scale,
               float angle, glm::vec3 rotation) {
    part->position = position;
    part->scale = scale;
    part->angle = angle;
    part->rotation = rotation;
    parts.push_back(part);
}

void Peca::desenhar(Shader& shader, bool selecionada) const {
    const glm::mat4 model = modelMatrix();
    shader.use();
    shader.setBool("selected", selecionada);
    for (std::size_t i = 0; i < parts.size(); i++) {
        parts[i]->draw(shader, model);
    }
}

void Peca::desenharSombra(Shader& sombra) const {
    const glm::mat4 model = modelMatrix();
    for (std::size_t i = 0; i < parts.size(); i++) {
        parts[i]->draw(sombra, model);
    }
}

bool Peca::intersectRay(glm::vec3 origin, glm::vec3 direction, float& distance) const {
    distance = HUGE_VALF;
    bool hit = false;
    const glm::mat4 model = modelMatrix();
    for (std::size_t i = 0; i < parts.size(); i++) {
        Mesh* part = parts[i];
        float candidate;
        if (part->intersectRay(origin, direction, model, candidate) && candidate < distance) {
            hit = true;
            distance = candidate;
        }
    }
    return hit;
}

void Peca::mover(int novaLinha, int novaColuna) {
    if (novaLinha < 0 || novaLinha >= 8 || novaColuna < 0 || novaColuna >= 8) return;
    linha = novaLinha;
    coluna = novaColuna;
    position = Tabuleiro::centro(linha, coluna);
}

std::string Peca::descricao() const {
    std::string texto = nomeTipo();
    if (branca) {
        texto += " branca ";
    } else {
        texto += " preta ";
    }
    texto += (char)('A' + coluna);
    texto += (char)('1' + linha);
    return texto;
}

std::vector<Peca*> criarPecas() {
    std::vector<Peca*> pecas;
    for (int lado = 0; lado < 2; lado++) {
        bool branca = lado == 0;
        int linhaPrincipal = 7;
        int linhaPeoes = 6;
        if (branca) {
            linhaPrincipal = 0;
            linhaPeoes = 1;
        }

        // Fileira principal: Torre, Cavalo, Bispo, Dama, Rei, Bispo, Cavalo, Torre.
        pecas.push_back(new Torre((int)pecas.size(), branca, linhaPrincipal, 0));
        pecas.push_back(new Cavalo((int)pecas.size(), branca, linhaPrincipal, 1));
        pecas.push_back(new Bispo((int)pecas.size(), branca, linhaPrincipal, 2));
        pecas.push_back(new Dama((int)pecas.size(), branca, linhaPrincipal, 3));
        pecas.push_back(new Rei((int)pecas.size(), branca, linhaPrincipal, 4));
        pecas.push_back(new Bispo((int)pecas.size(), branca, linhaPrincipal, 5));
        pecas.push_back(new Cavalo((int)pecas.size(), branca, linhaPrincipal, 6));
        pecas.push_back(new Torre((int)pecas.size(), branca, linhaPrincipal, 7));

        for (int coluna = 0; coluna < 8; coluna++) {
            pecas.push_back(new Peao((int)pecas.size(), branca, linhaPeoes, coluna));
        }
    }
    // O main passa a ser responsável por apagar as peças com delete.
    return pecas;
}
