#pragma once

#include <include/gl.h>

class Texture
{
    GLuint textureID = 0;

public:
    explicit Texture(const char* filePath);
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    void bind(GLuint textureUnit = 0) const;
};
