#include "Texture.h"
#include <glad/glad.h>   // 🔴 ОБОВʼЯЗКОВО тут теж
#include <stb_image.h>
#include <stdexcept>
#include <iostream>
#include <vector>

Texture::Texture() {
    // Пустий конструктор
}

Texture::Texture(const std::string& filepath, bool flipVertically, bool mipmaps)
    : useMipmaps(mipmaps) {
    LoadFromFile(filepath, flipVertically, mipmaps);
}

Texture::Texture(int width, int height, const glm::vec4& color)
    : width(width), height(height) {
    CreateColorTexture(color);
}

Texture::Texture(int width, int height, unsigned char* data, int channels)
    : width(width), height(height), channels(channels) {

    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);

    GLenum format = GL_RGBA;
    if (channels == 1) format = GL_RED;
    else if (channels == 2) format = GL_RG;
    else if (channels == 3) format = GL_RGB;
    else if (channels == 4) format = GL_RGBA;

    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0,
        format, GL_UNSIGNED_BYTE, data);

    SetupDefaultParameters();
    GenerateMipmaps();
}

Texture::~Texture() {
    if (id != 0) {
        glDeleteTextures(1, &id);
    }
}

void Texture::LoadFromFile(const std::string& filepath, bool flipVertically, bool mipmaps) {
    this->filepath = filepath;
    useMipmaps = mipmaps;

    // Завантажуємо дані зображення
    LoadImageData(filepath, flipVertically);

    // Створюємо OpenGL текстуру
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);

    // Визначаємо формат на основі кількості каналів
    GLenum internalFormat = GL_RGB8;
    GLenum format = GL_RGB;

    if (channels == 1) {
        internalFormat = GL_R8;
        format = GL_RED;
        type = HEIGHT; // Для карт висоти
    }
    else if (channels == 2) {
        internalFormat = GL_RG8;
        format = GL_RG;
    }
    else if (channels == 3) {
        internalFormat = GL_SRGB8;
        format = GL_RGB;
        type = DIFFUSE;
    }
    else if (channels == 4) {
        internalFormat = GL_SRGB8_ALPHA8;
        format = GL_RGBA;
        type = DIFFUSE;
    }

    // Завантажуємо текстуру
    glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0,
        format, GL_UNSIGNED_BYTE, nullptr); // Спочатку створюємо текстуру

    // Копіюємо дані
    unsigned char* data = stbi_load(filepath.c_str(), &width, &height, &channels, 0);
    if (data) {
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, width, height,
            format, GL_UNSIGNED_BYTE, data);
        stbi_image_free(data);

        std::cout << "Loaded texture: " << filepath
            << " (" << width << "x" << height
            << ", channels: " << channels << ")" << std::endl;
    }
    else {
        throw std::runtime_error("Failed to load texture: " + filepath);
    }

    // Налаштування параметрів
    SetupDefaultParameters();
    if (useMipmaps) {
        GenerateMipmaps();
    }

    glBindTexture(GL_TEXTURE_2D, 0);
}

void Texture::CreateColorTexture(const glm::vec4& color) {
    useMipmaps = true;
    // Створюємо текстуру з одного кольору
    std::vector<unsigned char> data(width * height * 4);

    for (int i = 0; i < width * height; ++i) {
        data[i * 4 + 0] = static_cast<unsigned char>(color.r * 255);
        data[i * 4 + 1] = static_cast<unsigned char>(color.g * 255);
        data[i * 4 + 2] = static_cast<unsigned char>(color.b * 255);
        data[i * 4 + 3] = static_cast<unsigned char>(color.a * 255);
    }

    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0,
        GL_RGBA, GL_UNSIGNED_BYTE, data.data());

    SetupDefaultParameters();

    std::cout << "Created color texture: " << width << "x" << height
        << " (color: " << color.r << ", " << color.g
        << ", " << color.b << ", " << color.a << ")" << std::endl;
}

void Texture::CreateEmpty(int width, int height, int internalFormat,
    int format, int type) {
    this->width = width;
    this->height = height;
    useMipmaps = false;

    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);

    glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0,
        format, type, nullptr);

    SetupDefaultParameters();

    std::cout << "Created empty texture: " << width << "x" << height
        << " (format: " << internalFormat << ")" << std::endl;
}

void Texture::LoadImageData(const std::string& filepath, bool flipVertically) {
    // Налаштовуємо фліп зображення
    stbi_set_flip_vertically_on_load(flipVertically);

    // Завантажуємо зображення для отримання розмірів
    int comp;
    unsigned char* data = stbi_load(filepath.c_str(), &width, &height, &comp, 0);

    if (data) {
        channels = comp;
        stbi_image_free(data);
    }
    else {
        throw std::runtime_error("Failed to load image data: " + filepath);
    }
}

void Texture::SetupDefaultParameters() {
    // Налаштування параметрів текстури за замовчуванням
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
        useMipmaps ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

#ifdef GL_TEXTURE_MAX_ANISOTROPY_EXT
    if (useMipmaps) {
        GLfloat maxAnisotropy = 0.0f;
        glGetFloatv(GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT, &maxAnisotropy);
        if (maxAnisotropy > 0.0f) {
            glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, maxAnisotropy);
        }
    }
#endif

    // Для прозорих текстур використовуємо інші налаштування
    if (channels == 4) {
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    }
}

void Texture::SetWrapMode(int wrapS, int wrapT) {
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapS);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapT);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void Texture::SetFilterMode(int minFilter, int magFilter) {
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minFilter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, magFilter);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void Texture::GenerateMipmaps() {
    glBindTexture(GL_TEXTURE_2D, id);
    glGenerateMipmap(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void Texture::Bind(unsigned int slot) const {
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D, id);
}

void Texture::Unbind() const {
    glBindTexture(GL_TEXTURE_2D, 0);
}

// Статичні методи
std::shared_ptr<Texture> Texture::CreateFromFile(const std::string& filepath,
    bool flipVertically, bool mipmaps) {
    return std::make_shared<Texture>(filepath, flipVertically, mipmaps);
}

std::shared_ptr<Texture> Texture::CreateColor(const glm::vec4& color) {
    auto texture = std::make_shared<Texture>();
    texture->CreateColorTexture(color);
    return texture;
}

std::shared_ptr<Texture> Texture::CreateEmpty(int width, int height) {
    auto texture = std::make_shared<Texture>();
    texture->CreateEmpty(width, height, GL_RGBA, GL_RGBA, GL_UNSIGNED_BYTE);
    return texture;
}