#ifndef PECA_H
#define PECA_H

#include "Mesh.h"
#include "Texture.h"
#include <string>
#include <vector>

// Classe base das peças; cada tipo de peça herda de Peca e monta suas próprias partes.
class Peca : public Object {
public:
    Peca(int id, bool branca, int linha, int coluna);
    virtual ~Peca();

    virtual const char* nomeTipo() const = 0;

    void desenhar(Shader& cor, Shader& textura, const Texture& texMadeira,
                  const Texture& texDetalhe, bool selecionada) const;
    void desenharSombra(Shader& sombra) const;
    bool intersectRay(glm::vec3 origin, glm::vec3 direction, float& distance) const;
    void mover(int novaLinha, int novaColuna);
    std::string descricao() const;

    int id;
    bool branca;
    int linha, coluna;

protected:
    glm::vec3 corBase() const;
    glm::vec3 corDetalhe() const;
    void montarBase();
    void add(Mesh* part, glm::vec3 position, glm::vec3 scale,
             float angle = 0.0f, glm::vec3 rotation = glm::vec3(1, 0, 0));
    void addDetalhe(Mesh* part, glm::vec3 position, glm::vec3 scale,
                    float angle = 0.0f, glm::vec3 rotation = glm::vec3(1, 0, 0));
    void addCor(Mesh* part, glm::vec3 position, glm::vec3 scale,
                float angle = 0.0f, glm::vec3 rotation = glm::vec3(1, 0, 0));

private:
    Peca(const Peca&);
    Peca& operator=(const Peca&);
    std::vector<Mesh*> parts;
};

std::vector<Peca*> criarPecas();

#endif
