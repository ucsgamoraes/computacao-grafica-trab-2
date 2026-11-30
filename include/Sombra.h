#ifndef SOMBRA_H
#define SOMBRA_H

#include <GL/glew.h>

// Mapa de profundidade (Shadow Mapping) seguindo LearnOpenGL:
// https://learnopengl.com/Advanced-Lighting/Shadows/Shadow-Mapping
class Sombra {
public:
    Sombra(int largura = 2048, int altura = 2048);
    ~Sombra();

    bool isValid() const { return valid; }
    void iniciarPasso() const;
    void encerrarPasso(int larguraJanela, int alturaJanela) const;
    void bindMapa(unsigned int unidade = 1) const;

private:
    Sombra(const Sombra&);
    Sombra& operator=(const Sombra&);
    unsigned int depthMapFBO;
    unsigned int depthMap;
    int largura, altura;
    bool valid;
};

#endif
