#pragma once

#include <include/gl.h>

class Cubemap
{
    GLuint textureID = 0;

public:
    Cubemap(const char* positiveX, const char* negativeX,
            const char* positiveY, const char* negativeY,
            const char* positiveZ, const char* negativeZ);
    ~Cubemap();

    Cubemap(const Cubemap&) = delete;
    Cubemap& operator=(const Cubemap&) = delete;

    void bind(GLuint textureUnit = 0) const;
};
