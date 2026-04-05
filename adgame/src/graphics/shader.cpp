#include "shader.hpp"
#include "src/error/printer.hpp"

Shader::Shader(const char *vertexSource, const char *fragmentSource) {
    // 创建着色器程序
    _programID = glCreateProgram();
    // 编译顶点着色器
    GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexSource);
    glAttachShader(_programID, vertexShader);
    // 编译片段着色器
    GLuint fragmentShader =
            compileShader(GL_FRAGMENT_SHADER, fragmentSource);
    glAttachShader(_programID, fragmentShader);
    // 链接着色器程序
    glLinkProgram(_programID);
    // 检查链接状态
    GLint success;
    glGetProgramiv(_programID, GL_LINK_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetProgramInfoLog(_programID, 512, nullptr, infoLog);
        eprint("Shader program linking failed:", infoLog);
    }
    // 删除着色器对象，程序链接后不再需要
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

Shader::~Shader() {
    glDeleteProgram(_programID);
}

GLuint Shader::compileShader(GLenum type, const char *source) {
    GLuint shader = glCreateShader(type);
    const char *sourceCStr = source;
    glShaderSource(shader, 1, &sourceCStr, nullptr);
    glCompileShader(shader);
    // 检查编译状态
    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        eprint("Shader compilation failed:", infoLog);
    }
    return shader;
}

GLint Shader::getUniformLocation(const std::string &name) {
    // 尝试从缓存中获取 uniform 变量的位置
    auto it = _uniformCache.find(name);
    if (it != _uniformCache.end()) {
        return it->second;
    }
    // 如果缓存中没有，调用 glGetUniformLocation，并将结果存入缓存
    GLint location = glGetUniformLocation(_programID, name.c_str());
    if (location == -1) {
        eprint("Uniform variable not found:", name);
        return location;
    }
    _uniformCache[name] = location;
    return location;
}