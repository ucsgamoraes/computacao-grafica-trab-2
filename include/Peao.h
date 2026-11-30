#ifndef PEAO_H
#define PEAO_H

#include "Peca.h"

class Peao : public Peca {
public:
    Peao(int id, bool branca, int linha, int coluna);
    const char* nomeTipo() const;
};

#endif
