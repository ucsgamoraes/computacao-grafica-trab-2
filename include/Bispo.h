#ifndef BISPO_H
#define BISPO_H

#include "Peca.h"

class Bispo : public Peca {
public:
    Bispo(int id, bool branca, int linha, int coluna);
    const char* nomeTipo() const;
};

#endif
