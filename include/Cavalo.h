#ifndef CAVALO_H
#define CAVALO_H

#include "Peca.h"

class Cavalo : public Peca {
public:
    Cavalo(int id, bool branca, int linha, int coluna);
    const char* nomeTipo() const;
};

#endif
