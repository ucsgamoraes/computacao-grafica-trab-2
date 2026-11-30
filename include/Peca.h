#ifndef PECA_H
#define PECA_H

#include "Mesh.h"

enum TipoPeca { Peao, Torre, Cavalo, Bispo, Dama, Rei };

// Composição de partes adaptada de Banrisul, no exemplo GLFW_Cubo_OO.
class Peca : public Object {
public:
    Peca(int id, TipoPeca tipo, bool branca, int linha, int coluna);
    ~Peca();
    void desenhar(Shader& cor, Shader& textura, bool selecionada) const;
    bool intersectRay(glm::vec3 origin, glm::vec3 direction, float& distance) const;
    void mover(int novaLinha, int novaColuna);
    std::string descricao() const;

    int id;
    TipoPeca tipo;
    bool branca;
    int linha, coluna;

private:
    Peca(const Peca&);
    Peca& operator=(const Peca&);
    void add(Mesh* part, glm::vec3 position, glm::vec3 scale,
             float angle = 0.0f, glm::vec3 rotation = glm::vec3(1, 0, 0));
    void enfeite(Mesh* part, glm::vec3 position, glm::vec3 scale);
    std::vector<Mesh*> parts;
    void init();
};

std::vector<Peca*> criarPecas();

#endif
