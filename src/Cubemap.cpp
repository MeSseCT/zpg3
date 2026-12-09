#include "Cubemap.h"
#include <include/stb_image.h>
#include <iostream>

Cubemap::Cubemap(const char* positiveX, const char* negativeX,
                 const char* positiveY, const char* negativeY,
                 const char* positiveZ, const char* negativeZ)
{
    const char* faces[] = {
        positiveX, negativeX,
        positiveY, negativeY,
        positiveZ, negativeZ
    };

    glGenTextures(1, &textureID); // generate ID texture
    glBindTexture(GL_TEXTURE_CUBE_MAP, textureID); // connect texture 
    stbi_set_flip_vertically_on_load(false);

    for (int i = 0; i < 6; ++i)
    {
        int width;
        int height;
        int channels;
        unsigned char* data = stbi_load(faces[i], &width, &height, &channels, 3);

        if (data == nullptr)
        {
            std::cerr << "Error loading cubemap texture: " << faces[i] << std::endl;
            continue;
        }

        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB,
                     width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        stbi_image_free(data);
    }

    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
}

Cubemap::~Cubemap()
{
    glDeleteTextures(1, &textureID);
}

void Cubemap::bind(GLuint textureUnit) const
{
    glActiveTexture(GL_TEXTURE0 + textureUnit);
    glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);
}
