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
        return glm::vec3(0.95f, 0.85f, 0.68f);
    }
    return glm::vec3(0.48f, 0.28f, 0.16f);
}

glm::vec3 Peca::corDetalhe() const {
    if (branca) {
        return glm::vec3(0.92f, 0.78f, 0.48f);
    }
    return glm::vec3(0.64f, 0.45f, 0.27f);
}

void Peca::montarBase() {
    glm::vec3 cor = corBase();
    glm::vec3 detalhe = corDetalhe();
    add(new Cilindro(cor), glm::vec3(0.0f, 0.06f, 0.0f), glm::vec3(0.72f, 0.12f, 0.72f));
    add(new Cilindro(cor), glm::vec3(0.0f, 0.17f, 0.0f), glm::vec3(0.58f, 0.10f, 0.58f));
    addDetalhe(new Cilindro(detalhe), glm::vec3(0.0f, 0.23f, 0.0f), glm::vec3(0.50f, 0.03f, 0.50f));
}

void Peca::add(Mesh* part, glm::vec3 position, glm::vec3 scale,
               float angle, glm::vec3 rotation) {
    part->material = MATERIAL_MADEIRA;
    part->position = position;
    part->scale = scale;
    part->angle = angle;
    part->rotation = rotation;
    parts.push_back(part);
}

void Peca::addDetalhe(Mesh* part, glm::vec3 position, glm::vec3 scale,
                      float angle, glm::vec3 rotation) {
    part->material = MATERIAL_DETALHE;
    part->position = position;
    part->scale = scale;
    part->angle = angle;
    part->rotation = rotation;
    parts.push_back(part);
}

void Peca::addCor(Mesh* part, glm::vec3 position, glm::vec3 scale,
                  float angle, glm::vec3 rotation) {
    part->material = MATERIAL_COR;
    part->position = position;
    part->scale = scale;
    part->angle = angle;
    part->rotation = rotation;
    parts.push_back(part);
}

// Cada parte escolhe seu shader e textura: madeira, detalhe (mármore) ou cor.
void Peca::desenhar(Shader& cor, Shader& textura, const Texture& texMadeira,
                    const Texture& texDetalhe, bool selecionada) const {
    const glm::mat4 model = modelMatrix();
    for (std::size_t i = 0; i < parts.size(); i++) {
        Mesh* part = parts[i];
        if (part->material == MATERIAL_COR) {
            cor.use();
            cor.setBool("selected", selecionada);
            part->draw(cor, model);
        } else {
            textura.use();
            textura.setBool("selected", selecionada);
            if (part->material == MATERIAL_DETALHE) {
                texDetalhe.bind(0);
            } else {
                texMadeira.bind(0);
            }
            part->draw(textura, model);
        }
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
