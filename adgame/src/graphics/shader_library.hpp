#ifndef ADGAME_SHADER_LIBRARY_HPP
#define ADGAME_SHADER_LIBRARY_HPP

#include "shader.hpp"

class ShaderLibrary {
public:
    static void init();

    static Shader &defaultShader();

};


#endif //ADGAME_SHADER_LIBRARY_HPP
