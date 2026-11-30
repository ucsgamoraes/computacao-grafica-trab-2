#include "Peca.h"
#include "Cube.h"
#include "Primitivas.h"
#include "Tabuleiro.h"
#include <cmath>

Peca::Peca(int id, TipoPeca tipo, bool branca, int linha, int coluna) {
    this->id = id;
    this->tipo = tipo;
    this->branca = branca;
    this->linha = linha;
    this->coluna = coluna;
    mover(linha, coluna);
    angle = 0.0f;
    if (!branca) {
        angle = 180.0f;
    }
    init();
}

Peca::~Peca() {
    // Cada parte foi criada com new e pertence somente a esta peça.
    for (std::size_t i = 0; i < parts.size(); i++) {
        delete parts[i];
    }
}

void Peca::add(Mesh* part, glm::vec3 position, glm::vec3 scale,
               float angle, glm::vec3 rotation) {
    part->position = position;
    part->scale = scale;
    part->angle = angle;
    part->rotation = rotation;
    parts.push_back(part);
}

void Peca::enfeite(Mesh* part, glm::vec3 position, glm::vec3 scale) {
    part->texturizada = false;
    add(part, position, scale);
}

void Peca::init() {
    // A textura só tem os veios em cinza; esta cor dá o tom da madeira.
    glm::vec3 color;
    if (branca) {
        color = glm::vec3(0.96f, 0.84f, 0.62f);
    } else {
        color = glm::vec3(0.40f, 0.22f, 0.12f);
    }
    add(new Cilindro(color), glm::vec3(0,0.06f,0), glm::vec3(0.72f,0.12f,0.72f));
    add(new Cilindro(color), glm::vec3(0,0.17f,0), glm::vec3(0.58f,0.10f,0.58f));

    switch (tipo) {
    case Peao:
        add(new Cilindro(color), glm::vec3(0,0.42f,0), glm::vec3(0.30f,0.40f,0.30f));
        add(new Cilindro(color), glm::vec3(0,0.65f,0), glm::vec3(0.43f,0.08f,0.43f));
        enfeite(new Esfera(color), glm::vec3(0,0.86f,0), glm::vec3(0.40f,0.40f,0.40f));
        break;
    case Torre:
        add(new Cilindro(color), glm::vec3(0,0.49f,0), glm::vec3(0.46f,0.54f,0.46f));
        add(new Cilindro(color), glm::vec3(0,0.82f,0), glm::vec3(0.65f,0.14f,0.65f));
        for (int x = -1; x <= 1; x += 2) {
            for (int z = -1; z <= 1; z += 2) {
                enfeite(new Cube(color), glm::vec3(0.21f*x,1.0f,0.21f*z), glm::vec3(0.19f,0.24f,0.19f));
            }
        }
        break;
    case Cavalo: {
        add(new Cube(color), glm::vec3(0,0.53f,-0.02f), glm::vec3(0.30f,0.67f,0.33f), 22.0f);
        add(new Cube(color), glm::vec3(0,0.94f,0.13f), glm::vec3(0.36f,0.30f,0.44f));
        add(new Cube(color), glm::vec3(0,0.88f,0.40f), glm::vec3(0.30f,0.20f,0.30f));
        for (int x = -1; x <= 1; x += 2) {
            enfeite(new Prisma(color), glm::vec3(0.11f*x,1.19f,0.02f), glm::vec3(0.12f,0.25f,0.14f));
        }
        glm::vec3 eye;
        if (branca) {
            eye = glm::vec3(0.08f);
        } else {
            eye = glm::vec3(0.9f,0.8f,0.6f);
        }
        for (int x = -1; x <= 1; x += 2) {
            enfeite(new Esfera(eye), glm::vec3(0.181f*x,0.99f,0.24f), glm::vec3(0.06f,0.06f,0.06f));
        }
        break;
    }
    case Bispo:
        add(new Cilindro(color), glm::vec3(0,0.55f,0), glm::vec3(0.32f,0.66f,0.32f));
        add(new Cilindro(color), glm::vec3(0,0.93f,0), glm::vec3(0.50f,0.10f,0.50f));
        // Duas metades deixam um entalhe visível na mitra.
        for (int x = -1; x <= 1; x += 2) {
            add(new Prisma(color), glm::vec3(0.12f*x,1.18f,0), glm::vec3(0.21f,0.44f,0.34f));
        }
        enfeite(new Esfera(color), glm::vec3(0,1.46f,0), glm::vec3(0.13f,0.13f,0.13f));
        break;
    case Dama:
        add(new Cilindro(color), glm::vec3(0,0.58f,0), glm::vec3(0.33f,0.72f,0.33f));
        add(new Cilindro(color), glm::vec3(0,1.0f,0), glm::vec3(0.56f,0.12f,0.56f));
        add(new Esfera(color), glm::vec3(0,1.19f,0), glm::vec3(0.38f,0.34f,0.38f));
        add(new Cilindro(color), glm::vec3(0,1.37f,0), glm::vec3(0.51f,0.10f,0.51f));
        for (int i = 0; i < 6; ++i) {
            const float a = (2.0f * 3.14159265358979323846f) * i / 6;
            enfeite(new Esfera(color), glm::vec3(0.22f*std::cos(a),1.50f,0.22f*std::sin(a)), glm::vec3(0.14f,0.19f,0.14f));
        }
        break;
    case Rei:
        add(new Cilindro(color), glm::vec3(0,0.62f,0), glm::vec3(0.39f,0.80f,0.39f));
        add(new Cilindro(color), glm::vec3(0,1.08f,0), glm::vec3(0.56f,0.12f,0.56f));
        add(new Esfera(color), glm::vec3(0,1.29f,0), glm::vec3(0.40f,0.34f,0.40f));
        enfeite(new Cube(color), glm::vec3(0,1.65f,0), glm::vec3(0.12f,0.40f,0.12f));
        enfeite(new Cube(color), glm::vec3(0,1.72f,0), glm::vec3(0.40f,0.12f,0.12f));
        break;
    }
}

// Cada parte escolhe seu programa: corpo com textura, enfeites com cor.
void Peca::desenhar(Shader& cor, Shader& textura, bool selecionada) const {
    const glm::mat4 model = modelMatrix();
    for (std::size_t i = 0; i < parts.size(); i++) {
        Mesh* part = parts[i];
        if (part->texturizada) {
            textura.use();
            textura.setBool("selected", selecionada);
            part->draw(textura, model);
        } else {
            cor.use();
            cor.setBool("selected", selecionada);
            part->draw(cor, model);
        }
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
    const char* names[] = {"Peao", "Torre", "Cavalo", "Bispo", "Dama", "Rei"};
    std::string texto = names[tipo];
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
    const TipoPeca ordem[] = {Torre, Cavalo, Bispo, Dama, Rei, Bispo, Cavalo, Torre};
    for (int lado = 0; lado < 2; lado++) {
        bool branca = lado == 0;
        int linhaPrincipal = 7;
        int linhaPeoes = 6;
        if (branca) {
            linhaPrincipal = 0;
            linhaPeoes = 1;
        }
        for (int coluna = 0; coluna < 8; coluna++) {
            int id = (int)pecas.size();
            Peca* principal = new Peca(id, ordem[coluna], branca, linhaPrincipal, coluna);
            pecas.push_back(principal);
            id = (int)pecas.size();
            Peca* peao = new Peca(id, Peao, branca, linhaPeoes, coluna);
            pecas.push_back(peao);
        }
    }
    // O main passa a ser responsável por apagar as peças com delete.
    return pecas;
}
