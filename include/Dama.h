#ifndef DAMA_H
#define DAMA_H

#include "Peca.h"

class Dama : public Peca {
public:
    Dama(int id, bool branca, int linha, int coluna);
    const char* nomeTipo() const;
};

#endif
