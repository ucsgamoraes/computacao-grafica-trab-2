#include "Sombra.h"
#include <iostream>

Sombra::Sombra(int largura, int altura) {
    this->largura = largura;
    this->altura = altura;
    depthMapFBO = 0;
    depthMap = 0;
    valid = false;

    glGenFramebuffers(1, &depthMapFBO);

    glGenTextures(1, &depthMap);
    glBindTexture(GL_TEXTURE_2D, depthMap);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, largura, altura, 0,
                 GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

    glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthMap, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        std::cerr << "Erro ao criar framebuffer do mapa de sombras." << std::endl;
    } else {
        valid = true;
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

Sombra::~Sombra() {
    if (depthMap) glDeleteTextures(1, &depthMap);
    if (depthMapFBO) glDeleteFramebuffers(1, &depthMapFBO);
}

void Sombra::iniciarPasso() const {
    glViewport(0, 0, largura, altura);
    glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
    glClear(GL_DEPTH_BUFFER_BIT);
}

void Sombra::encerrarPasso(int larguraJanela, int alturaJanela) const {
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, larguraJanela, alturaJanela);
}

void Sombra::bindMapa(unsigned int unidade) const {
    glActiveTexture(GL_TEXTURE0 + unidade);
    glBindTexture(GL_TEXTURE_2D, depthMap);
}
