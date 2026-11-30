#ifndef REI_H
#define REI_H

#include "Peca.h"

class Rei : public Peca {
public:
    Rei(int id, bool branca, int linha, int coluna);
    const char* nomeTipo() const;
};

#endif
