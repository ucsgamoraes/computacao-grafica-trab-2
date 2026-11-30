#ifndef TORRE_H
#define TORRE_H

#include "Peca.h"

class Torre : public Peca {
public:
    Torre(int id, bool branca, int linha, int coluna);
    const char* nomeTipo() const;
};

#endif
