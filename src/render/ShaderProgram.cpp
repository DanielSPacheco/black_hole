#include "render/ShaderProgram.hpp"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>

#include <GL/glew.h>

namespace black_hole::render {
namespace {

std::string readFile(const std::filesystem::path& path) {
    std::ifstream file(path);
    if (!file) {
        std::cerr << "Shader source read failed [" << path.string() << "]: could not open file\n";
        return {};
    }

    std::ostringstream source;
    source << file.rdbuf();
    return source.str();
}

GLuint compileShader(GLenum type, const std::filesystem::path& path) {
    const std::string source = readFile(path);
    if (source.empty()) {
        return 0;
    }

    const GLuint shader = glCreateShader(type);
    const char* sourceText = source.c_str();
    glShaderSource(shader, 1, &sourceText, nullptr);
    glCompileShader(shader);

    GLint success = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    GLint logLength = 0;
    glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
    if (logLength > 1) {
        std::string log(static_cast<std::size_t>(logLength), '\0');
        glGetShaderInfoLog(shader, logLength, nullptr, log.data());
        std::cerr << "Shader compilation log [" << path.string() << "]:\n" << log;
    }

    if (success != GL_TRUE) {
        std::cerr << "Shader compilation failed [" << path.string() << "]\n";
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

GLuint linkProgram(GLuint first, GLuint second, const std::filesystem::path& firstPath,
                   const std::filesystem::path& secondPath) {
    const GLuint program = glCreateProgram();
    glAttachShader(program, first);
    glAttachShader(program, second);
    glLinkProgram(program);

    GLint success = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    GLint logLength = 0;
    glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);
    if (logLength > 1) {
        std::string log(static_cast<std::size_t>(logLength), '\0');
        glGetProgramInfoLog(program, logLength, nullptr, log.data());
        std::cerr << "Shader link log [" << firstPath.string() << ", "
                  << secondPath.string() << "]:\n" << log;
    }

    glDeleteShader(first);
    glDeleteShader(second);
    if (success != GL_TRUE) {
        std::cerr << "Shader program link failed [" << firstPath.string() << ", "
                  << secondPath.string() << "]\n";
        glDeleteProgram(program);
        return 0;
    }
    return program;
}

}  // namespace

ShaderProgram::~ShaderProgram() {
    destroy();
}

ShaderProgram::ShaderProgram(ShaderProgram&& other) noexcept : program_(other.program_) {
    other.program_ = 0;
}

ShaderProgram& ShaderProgram::operator=(ShaderProgram&& other) noexcept {
    if (this != &other) {
        destroy();
        program_ = other.program_;
        other.program_ = 0;
    }
    return *this;
}

bool ShaderProgram::load(const std::filesystem::path& vertex,
                         const std::filesystem::path& fragment) {
    const GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertex);
    if (vertexShader == 0) {
        return false;
    }
    const GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragment);
    if (fragmentShader == 0) {
        glDeleteShader(vertexShader);
        return false;
    }

    const GLuint linkedProgram = linkProgram(vertexShader, fragmentShader, vertex, fragment);
    if (linkedProgram == 0) {
        return false;
    }
    destroy();
    program_ = linkedProgram;
    return true;
}

bool ShaderProgram::loadCompute(const std::filesystem::path& compute) {
    const GLuint shader = compileShader(GL_COMPUTE_SHADER, compute);
    if (shader == 0) {
        return false;
    }

    const GLuint linkedProgram = glCreateProgram();
    glAttachShader(linkedProgram, shader);
    glLinkProgram(linkedProgram);
    GLint success = GL_FALSE;
    glGetProgramiv(linkedProgram, GL_LINK_STATUS, &success);
    GLint logLength = 0;
    glGetProgramiv(linkedProgram, GL_INFO_LOG_LENGTH, &logLength);
    if (logLength > 1) {
        std::string log(static_cast<std::size_t>(logLength), '\0');
        glGetProgramInfoLog(linkedProgram, logLength, nullptr, log.data());
        std::cerr << "Compute shader link log [" << compute.string() << "]:\n" << log;
    }
    glDeleteShader(shader);
    if (success != GL_TRUE) {
        std::cerr << "Compute shader program link failed [" << compute.string() << "]\n";
        glDeleteProgram(linkedProgram);
        return false;
    }

    destroy();
    program_ = linkedProgram;
    return true;
}

void ShaderProgram::use() const {
    glUseProgram(program_);
}

void ShaderProgram::destroy() {
    if (program_ != 0) {
        glDeleteProgram(program_);
        program_ = 0;
    }
}

unsigned int ShaderProgram::id() const { return program_; }
bool ShaderProgram::valid() const { return program_ != 0; }

}  // namespace black_hole::render
