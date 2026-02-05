#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <cstdint>
#include <string>
#include <unordered_map>

class Shader {
public:
    Shader() = default;
    Shader(const std::string& vsPath, const std::string& fsPath);
    Shader(const std::string& vsPath, const std::string& fsPath, const std::string& gsPath);
    ~Shader();


    void Use() const;
    void Bind() const { Use(); }
    void Unbind() const;


    void Compile(const std::string& vertexSrc, const std::string& fragmentSrc);
    void Compile(const std::string& vertexSrc, const std::string& fragmentSrc,
        const std::string& geometrySrc);


    void LoadFromFile(const std::string& vsPath, const std::string& fsPath);
    void LoadFromFile(const std::string& vsPath, const std::string& fsPath,
        const std::string& gsPath);


    void LoadFromFiles(const std::string& vsPath, const std::string& fsPath) {
        LoadFromFile(vsPath, fsPath);
    }
    void LoadFromFiles(const std::string& vsPath, const std::string& fsPath,
        const std::string& gsPath) {
        LoadFromFile(vsPath, fsPath, gsPath);
    }

    void SetBool(const std::string& name, bool value) const;
    void SetInt(const std::string& name, int value) const;
    void SetFloat(const std::string& name, float value) const;
    void SetVec2(const std::string& name, const glm::vec2& value) const;
    void SetVec2(const std::string& name, float x, float y) const;
    void SetVec3(const std::string& name, const glm::vec3& value) const;
    void SetVec3(const std::string& name, float x, float y, float z) const;
    void SetVec4(const std::string& name, const glm::vec4& value) const;
    void SetVec4(const std::string& name, float x, float y, float z, float w) const;
    void SetMat2(const std::string& name, const glm::mat2& mat) const;
    void SetMat3(const std::string& name, const glm::mat3& mat) const;
    void SetMat4(const std::string& name, const glm::mat4& mat) const;

  
    void SetFloat(const std::string& name, float value1, float value2) const {
        SetVec2(name, value1, value2);
    }
    void SetFloat(const std::string& name, float value1, float value2, float value3) const {
        SetVec3(name, value1, value2, value3);
    }
    void SetFloat(const std::string& name, float value1, float value2, float value3, float value4) const {
        SetVec4(name, value1, value2, value3, value4);
    }

 
    bool IsValid() const { return id != 0; }
    unsigned int GetID() const { return id; }

    static void ResetUsageStats();
    static uint32_t GetShaderSwitches();
    static void SetActiveProgram(unsigned int programId);

   
    int GetUniformLocation(const std::string& name) const;
    bool HasUniform(const std::string& name) const;

private:
    unsigned int id = 0;

    mutable std::unordered_map<std::string, int> uniformLocationCache;

    static unsigned int activeProgram;
    static uint32_t shaderSwitchCount;


    unsigned int CompileShader(unsigned int type, const std::string& src);
    std::string LoadFile(const std::string& path);
    void CheckCompileErrors(unsigned int shader, const std::string& type);
    void CheckLinkErrors();
};