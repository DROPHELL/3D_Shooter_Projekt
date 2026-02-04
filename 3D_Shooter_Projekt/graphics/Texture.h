#pragma once
#include <string>
#include <iostream>
#include <ctime>
#include <glad/glad.h>   // 🔴 ОБОВʼЯЗКОВО
#include <glm/glm.hpp>
#include <memory>

class Texture {
public:
    // Конструктори для різних типів текстур
    Texture();
    Texture(const std::string& filepath, bool flipVertically = true, bool mipmaps = true);
    Texture(int width, int height, const glm::vec4& color = glm::vec4(1.0f)); // Color texture
    Texture(int width, int height, unsigned char* data, int channels = 4);
    ~Texture();

    // Завантаження/створення
    void LoadFromFile(const std::string& filepath, bool flipVertically = true, bool mipmaps = true);
    void CreateColorTexture(const glm::vec4& color = glm::vec4(1.0f));
    void CreateEmpty(int width, int height, int internalFormat = GL_RGBA,
        int format = GL_RGBA, int type = GL_UNSIGNED_BYTE);

    // Прив'язка текстури 
    void Bind(unsigned int slot = 0) const;
    void Unbind() const;

    // Налаштування параметрів
    void SetWrapMode(int wrapS, int wrapT);
    void SetFilterMode(int minFilter, int magFilter);
    void GenerateMipmaps();

    // Геттери
    unsigned int GetID() const { return id; }
    int GetWidth() const { return width; }
    int GetHeight() const { return height; }
    int GetChannels() const { return channels; }
    bool IsValid() const { return id != 0; }

    // Типи текстур
    enum Type {
        DIFFUSE,
        SPECULAR,
        NORMAL,
        HEIGHT,
        EMISSION,
        CUBEMAP
    };

    Type GetType() const { return type; }
    void SetType(Type newType) { type = newType; }

    // Статичні методи для створення текстур
    static std::shared_ptr<Texture> CreateFromFile(const std::string& filepath,
        bool flipVertically = true, bool mipmaps = true);
    static std::shared_ptr<Texture> CreateColor(const glm::vec4& color);
    static std::shared_ptr<Texture> CreateEmpty(int width, int height);

private:
    unsigned int id = 0;
    int width = 0;
    int height = 0;
    int channels = 0;
    bool useMipmaps = true;
    Type type = DIFFUSE;
    std::string filepath;

    // Приватні методи
    void SetupDefaultParameters();
    void LoadImageData(const std::string& filepath, bool flipVertically);
};