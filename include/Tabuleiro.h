#ifndef TABULEIRO_H
#define TABULEIRO_H

#include "Cube.h"
#include <vector>

class Tabuleiro {
public:
    Tabuleiro();
    ~Tabuleiro();
    void drawCasas(Shader& shader) const;
    void drawBase(Shader& shader) const;
    static glm::vec3 centro(int linha, int coluna);
    static bool casa(glm::vec3 ponto, int& linha, int& coluna);

private:
    Tabuleiro(const Tabuleiro&);
    Tabuleiro& operator=(const Tabuleiro&);
    Cube base;
    std::vector<Cube*> casas;
};

#endif
