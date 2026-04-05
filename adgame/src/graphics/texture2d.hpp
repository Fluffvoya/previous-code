#ifndef ADGAME_TEXTURE2D_HPP
#define ADGAME_TEXTURE2D_HPP

#include <cstdint>
#include <string>
#include "glad/glad.h"

class Texture2D {
    friend class ResourceLoader;

public:
    Texture2D();
    ~Texture2D();

    GLuint getTextureID() const { return _textureID; }

    void bind() const { glBindTexture(GL_TEXTURE_2D, _textureID); }

    void unbind() const { glBindTexture(GL_TEXTURE_2D, 0); }

    int32_t width{}, height{}, channels{}, size{};
private:
    GLuint _textureID{};
    uint8_t *_data{};
};

#endif //ADGAME_TEXTURE2D_HPP
