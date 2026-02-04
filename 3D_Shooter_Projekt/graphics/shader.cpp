#include "shader.h"
#include <glm/glm.hpp>
#include <glad/glad.h>
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>

// Конструктор за замовчуванням вже є в .h

Shader::Shader(const std::string& vsPath, const std::string& fsPath) {
    LoadFromFile(vsPath, fsPath);
}

Shader::Shader(const std::string& vsPath, const std::string& fsPath, const std::string& gsPath) {
    LoadFromFile(vsPath, fsPath, gsPath);
}

Shader::~Shader() {
    if (id != 0) {
        glDeleteProgram(id);
    }
}

void Shader::LoadFromFile(const std::string& vsPath, const std::string& fsPath) {
    std::string vertexSrc = LoadFile(vsPath);
    std::string fragmentSrc = LoadFile(fsPath);
    Compile(vertexSrc, fragmentSrc);
}

void Shader::LoadFromFile(const std::string& vsPath, const std::string& fsPath,
    const std::string& gsPath) {
    std::string vertexSrc = LoadFile(vsPath);
    std::string fragmentSrc = LoadFile(fsPath);
    std::string geometrySrc = LoadFile(gsPath);
    Compile(vertexSrc, fragmentSrc, geometrySrc);
}

void Shader::Compile(const std::string& vertexSrc, const std::string& fragmentSrc) {
    // Компіляція вершинного шейдера
    unsigned int vertexShader = CompileShader(GL_VERTEX_SHADER, vertexSrc);
    if (vertexShader == 0) return;

    // Компіляція фрагментного шейдера
    unsigned int fragmentShader = CompileShader(GL_FRAGMENT_SHADER, fragmentSrc);
    if (fragmentShader == 0) {
        glDeleteShader(vertexShader);
        return;
    }

    // Створення шейдерної програми
    id = glCreateProgram();
    glAttachShader(id, vertexShader);
    glAttachShader(id, fragmentShader);
    glLinkProgram(id);

    // Перевірка помилок лінкування
    CheckLinkErrors();

    // Видалення шейдерів (вони вже прив'язані до програми)
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    std::cout << "Shader program compiled successfully (ID: " << id << ")" << std::endl;
}

void Shader::Compile(const std::string& vertexSrc, const std::string& fragmentSrc,
    const std::string& geometrySrc) {
    // Компіляція вершинного шейдера
    unsigned int vertexShader = CompileShader(GL_VERTEX_SHADER, vertexSrc);
    if (vertexShader == 0) return;

    // Компіляція фрагментного шейдера
    unsigned int fragmentShader = CompileShader(GL_FRAGMENT_SHADER, fragmentSrc);
    if (fragmentShader == 0) {
        glDeleteShader(vertexShader);
        return;
    }

    // Компіляція геометричного шейдера
    unsigned int geometryShader = CompileShader(GL_GEOMETRY_SHADER, geometrySrc);
    if (geometryShader == 0) {
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        return;
    }

    // Створення шейдерної програми
    id = glCreateProgram();
    glAttachShader(id, vertexShader);
    glAttachShader(id, fragmentShader);
    glAttachShader(id, geometryShader);
    glLinkProgram(id);

    // Перевірка помилок лінкування
    CheckLinkErrors();

    // Видалення шейдерів
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    glDeleteShader(geometryShader);

    std::cout << "Shader program with geometry shader compiled successfully (ID: "
        << id << ")" << std::endl;
}

unsigned int Shader::CompileShader(unsigned int type, const std::string& src) {
    unsigned int shader = glCreateShader(type);
    const char* source = src.c_str();
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    int success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[1024];
        glGetShaderInfoLog(shader, 1024, nullptr, infoLog);
        std::cerr << "SHADER_COMPILATION_ERROR of type: "
                  << ((type == GL_VERTEX_SHADER) ? "VERTEX" :
                      (type == GL_FRAGMENT_SHADER) ? "FRAGMENT" : "OTHER")
                  << "\n" << infoLog << std::endl;
        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

std::string Shader::LoadFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Failed to open shader file: " << path << std::endl;
        return "";
    }

    std::stringstream ss;
    ss << file.rdbuf();
    file.close();

    return ss.str();
}

void Shader::CheckCompileErrors(unsigned int shader, const std::string& type) {
    int success;
    char infoLog[1024];

    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(shader, 1024, nullptr, infoLog);
        std::cerr << "SHADER_COMPILATION_ERROR of type: " << type << "\n"
            << infoLog << std::endl;
    }
}

void Shader::CheckLinkErrors() {
    int success;
    char infoLog[1024];

    glGetProgramiv(id, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(id, 1024, nullptr, infoLog);
        std::cerr << "PROGRAM_LINKING_ERROR\n" << infoLog << std::endl;
        glDeleteProgram(id);
        id = 0;
    }
}

// ВАЖЛИВО: Метод тепер const і використовує mutable cache
int Shader::GetUniformLocation(const std::string& name) const {
    // Перевірка кешу
    auto it = uniformLocationCache.find(name);
    if (it != uniformLocationCache.end()) {
        return it->second;
    }

    // Отримання локації
    int location = glGetUniformLocation(id, name.c_str());
    if (location == -1) {
        std::cerr << "Warning: Uniform '" << name << "' doesn't exist!" << std::endl;
    }

    // Збереження в кеш (можливо через mutable)
    uniformLocationCache[name] = location;
    return location;
}

bool Shader::HasUniform(const std::string& name) const {
    auto it = uniformLocationCache.find(name);
    if (it != uniformLocationCache.end()) {
        return it->second != -1;
    }

    int location = glGetUniformLocation(id, name.c_str());
    uniformLocationCache[name] = location;
    return location != -1;
}

void Shader::SetBool(const std::string& name, bool value) const {
    if (!HasUniform(name)) return;
    glUniform1i(GetUniformLocation(name), (int)value);
}

void Shader::SetInt(const std::string& name, int value) const {
    if (!HasUniform(name)) return;
    glUniform1i(GetUniformLocation(name), value);
}

void Shader::SetFloat(const std::string& name, float value) const {
    if (!HasUniform(name)) return;
    glUniform1f(GetUniformLocation(name), value);
}

void Shader::SetVec2(const std::string& name, const glm::vec2& value) const {
    if (!HasUniform(name)) return;
    glUniform2fv(GetUniformLocation(name), 1, &value[0]);
}

void Shader::SetVec2(const std::string& name, float x, float y) const {
    if (!HasUniform(name)) return;
    glUniform2f(GetUniformLocation(name), x, y);
}

void Shader::SetVec3(const std::string& name, const glm::vec3& value) const {
    if (!HasUniform(name)) return;
    glUniform3fv(GetUniformLocation(name), 1, &value[0]);
}

void Shader::SetVec3(const std::string& name, float x, float y, float z) const {
    if (!HasUniform(name)) return;
    glUniform3f(GetUniformLocation(name), x, y, z);
}

void Shader::SetVec4(const std::string& name, const glm::vec4& value) const {
    if (!HasUniform(name)) return;
    glUniform4fv(GetUniformLocation(name), 1, &value[0]);
}

void Shader::SetVec4(const std::string& name, float x, float y, float z, float w) const {
    if (!HasUniform(name)) return;
    glUniform4f(GetUniformLocation(name), x, y, z, w);
}

void Shader::SetMat2(const std::string& name, const glm::mat2& mat) const {
    if (!HasUniform(name)) return;
    glUniformMatrix2fv(GetUniformLocation(name), 1, GL_FALSE, &mat[0][0]);
}

void Shader::SetMat3(const std::string& name, const glm::mat3& mat) const {
    if (!HasUniform(name)) return;
    glUniformMatrix3fv(GetUniformLocation(name), 1, GL_FALSE, &mat[0][0]);
}

void Shader::SetMat4(const std::string& name, const glm::mat4& mat) const {
    if (!HasUniform(name)) return;
    glUniformMatrix4fv(GetUniformLocation(name), 1, GL_FALSE, &mat[0][0]);
}