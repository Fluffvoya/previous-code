#ifndef ADGAME_SHADER_HPP
#define ADGAME_SHADER_HPP

#include "glad/glad.h"
#include <string>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <unordered_map>

class Shader {
public:
    Shader(const char *vertexSource,const char *fragmentSource);

    ~Shader();

    void use() const { glUseProgram(_programID); }

    void unuse() const { glUseProgram(0); }

    GLuint getProgramID() const { return _programID; }

    void setUniform1f(const std::string &name, float value) {
        use();
        glUniform1f(getUniformLocation(name), value);
    }

    void setUniform2f(const std::string &name, float v0, float v1) {
        use();
        glUniform2f(getUniformLocation(name), v0, v1);
    }

    void setUniform3f(const std::string &name, float v0, float v1, float v2) {
        use();
        glUniform3f(getUniformLocation(name), v0, v1, v2);
    }

    void setUniform4f(const std::string &name, float v0, float v1, float v2,
                      float v3) {
        use();
        glUniform4f(getUniformLocation(name), v0, v1, v2, v3);
    }

    void setUniformMatrix4fv(const std::string &name, const glm::mat4 &value) {
        use();
        glUniformMatrix4fv(getUniformLocation(name), 1, GL_FALSE,
                           value_ptr(value));
    }

private:
    GLuint _programID;
    std::unordered_map<std::string, GLint> _uniformCache;

    static GLuint compileShader(GLenum type, const char *source);

    GLint getUniformLocation(const std::string &name);
};


#endif //ADGAME_SHADER_HPP
