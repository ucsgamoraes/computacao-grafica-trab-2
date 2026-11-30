#ifndef TEXTURE_H
#define TEXTURE_H

#include <GL/glew.h>
#include <string>

class Texture {
public:
    explicit Texture(const std::string& path, bool flip = true);
    ~Texture();

    bool isValid() const { return ID != 0; }
    void bind(unsigned int unit = 0) const;

private:
    // O objeto é dono de recursos e não deve ser copiado.
    Texture(const Texture&);
    Texture& operator=(const Texture&);
    unsigned int ID;
};

#endif
