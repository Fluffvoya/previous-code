#include "shader_library.hpp"

void ShaderLibrary::init() {
}

Shader &ShaderLibrary::defaultShader() {
    static Shader shader(R"(
#version 460 core
layout(location = 0) in vec2 a_Position;
layout(location = 1) in vec2 a_TexCoord;

uniform mat4 MVPMatrix;

out vec2 v_TexCoord;

void main() {
    v_TexCoord = a_TexCoord;
    gl_Position = MVPMatrix * vec4(a_Position, 0.0, 1.0);
}
    )",
                         R"(
#version 460 core
out vec4 color;
in vec2 v_TexCoord;

uniform vec4 spriteColor;
uniform sampler2D u_Texture; // 采样纹理的纹理单元

void main(){
    color = texture(u_Texture, v_TexCoord)*spriteColor;	// 采样
}
)"); // 第一次调用时初始化
    return shader;
}