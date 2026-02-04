#include "skybox.h"
#include "shader.h"
#include "loaders/AssetManager.h"
#include "core/camera.h"
#include <glad/glad.h>
#include <stb_image.h>
#include <stdexcept>
#include <iostream>
#include <array>
#include <glm/gtc/matrix_transform.hpp>

// Вершини для куба неба (36 вершин)
static const float skyboxVertices[] = {
    // positions          
    -1.0f,  1.0f, -1.0f,
    -1.0f, -1.0f, -1.0f,
     1.0f, -1.0f, -1.0f,
     1.0f, -1.0f, -1.0f,
     1.0f,  1.0f, -1.0f,
    -1.0f,  1.0f, -1.0f,

    -1.0f, -1.0f,  1.0f,
    -1.0f, -1.0f, -1.0f,
    -1.0f,  1.0f, -1.0f,
    -1.0f,  1.0f, -1.0f,
    -1.0f,  1.0f,  1.0f,
    -1.0f, -1.0f,  1.0f,

     1.0f, -1.0f, -1.0f,
     1.0f, -1.0f,  1.0f,
     1.0f,  1.0f,  1.0f,
     1.0f,  1.0f,  1.0f,
     1.0f,  1.0f, -1.0f,
     1.0f, -1.0f, -1.0f,

    -1.0f, -1.0f,  1.0f,
    -1.0f,  1.0f,  1.0f,
     1.0f,  1.0f,  1.0f,
     1.0f,  1.0f,  1.0f,
     1.0f, -1.0f,  1.0f,
    -1.0f, -1.0f,  1.0f,

    -1.0f,  1.0f, -1.0f,
     1.0f,  1.0f, -1.0f,
     1.0f,  1.0f,  1.0f,
     1.0f,  1.0f,  1.0f,
    -1.0f,  1.0f,  1.0f,
    -1.0f,  1.0f, -1.0f,

    -1.0f, -1.0f, -1.0f,
    -1.0f, -1.0f,  1.0f,
     1.0f, -1.0f, -1.0f,
     1.0f, -1.0f, -1.0f,
    -1.0f, -1.0f,  1.0f,
     1.0f, -1.0f,  1.0f
};

Skybox::Skybox() {
    // Конструктор за замовчуванням
}

Skybox::Skybox(const std::vector<std::string>& faces) {
    Initialize(faces);
}

Skybox::~Skybox() {
    if (vao != 0) glDeleteVertexArrays(1, &vao);
    if (vbo != 0) glDeleteBuffers(1, &vbo);
    if (cubemap != 0) glDeleteTextures(1, &cubemap);
}

void Skybox::Initialize() {
    // Використовуємо стандартні текстури неба
    std::vector<std::string> faces = GetDefaultFaces();
    Initialize(faces);
}

void Skybox::Initialize(const std::vector<std::string>& faces) {
    if (initialized) {
        std::cout << "Skybox already initialized" << std::endl;
        return;
    }

    // Створюємо геометрію куба
    CreateCube();

    // Завантажуємо текстури
    cubemap = LoadCubemap(faces);

    initialized = true;
    std::cout << "Skybox initialized with " << faces.size() << " textures" << std::endl;
}

void Skybox::CreateCube() {
    // Створюємо VAO та VBO
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);

    // Копіюємо вершини у буфер
    glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxVertices), skyboxVertices, GL_STATIC_DRAW);

    // Налаштовуємо атрибути вершин
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    glBindVertexArray(0);
}

unsigned int Skybox::LoadCubemap(const std::vector<std::string>& faces) {
    if (faces.size() != 6) {
        throw std::runtime_error("Skybox requires exactly 6 texture faces");
    }

    unsigned int textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);

    // Налаштування фліпу текстур
    stbi_set_flip_vertically_on_load(false);

    int width, height, nrChannels;
    for (unsigned int i = 0; i < faces.size(); i++) {
        unsigned char* data = stbi_load(faces[i].c_str(), &width, &height, &nrChannels, 0);

        if (data) {
            GLenum format;
            if (nrChannels == 1)
                format = GL_RED;
            else if (nrChannels == 3)
                format = GL_RGB;
            else if (nrChannels == 4)
                format = GL_RGBA;
            else {
                stbi_image_free(data);
                throw std::runtime_error("Unsupported number of channels in skybox texture");
            }

            glTexImage2D(
                GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,
                0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data
            );

            stbi_image_free(data);
            std::cout << "Loaded skybox texture: " << faces[i] << std::endl;
        }
        else {
            stbi_image_free(data);
            std::string errorMsg = "Failed to load skybox texture: " + faces[i];
            throw std::runtime_error(errorMsg);
        }
    }

    // Налаштування параметрів текстури
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    return textureID;
}

std::vector<std::string> Skybox::GetDefaultFaces() {
    // Стандартні текстури неба (можна замінити на свої)
    return {
        "Assets/Skybox/right.png",
        "Assets/Skybox/left.png",
        "Assets/Skybox/top.png",
        "Assets/Skybox/bottom.png",
        "Assets/Skybox/front.png",
        "Assets/Skybox/back.png"
    };
}

// Основний метод рендерингу (простий варіант)
void Skybox::Render(const Camera& camera, float aspectRatio) {
    if (!initialized || cubemap == 0) {
        std::cerr << "Skybox not initialized, skipping render" << std::endl;
        return;
    }

    // Отримуємо шейдер
    Shader* shader = AssetManager::GetShader("skybox");
    if (!shader) {
        std::cerr << "Skybox shader not found!" << std::endl;
        return;
    }

    // Обчислюємо матриці
    float fov = 45.0f;
    float nearPlane = 0.1f;
    float farPlane = 100.0f;
    glm::mat4 projection = glm::perspective(glm::radians(fov), aspectRatio, nearPlane, farPlane);
    glm::mat4 view = glm::mat4(glm::mat3(camera.GetViewMatrix())); // Без трансляції

    // Рендеримо
    RenderInternal(shader, view, projection);
}

// Метод рендерингу з готовою projection матрицею
void Skybox::Render(Renderer& renderer, const Camera& camera, const glm::mat4& projection) {
    if (!initialized || cubemap == 0) {
        std::cerr << "Skybox not initialized, skipping render" << std::endl;
        return;
    }

    // Отримуємо шейдер
    Shader* shader = AssetManager::GetShader("skybox");
    if (!shader) {
        std::cerr << "Skybox shader not found!" << std::endl;
        return;
    }

    // Обчислюємо view матрицю без трансляції
    glm::mat4 view = glm::mat4(glm::mat3(camera.GetViewMatrix()));

    // Рендеримо
    RenderInternal(shader, view, projection);
}

// Внутрішній метод рендерингу (спільна логіка)
void Skybox::RenderInternal(Shader* shader, const glm::mat4& view, const glm::mat4& projection) {
    if (!shader) return;

    // Зберігаємо поточний стан OpenGL
    GLint prevDepthFunc;
    GLboolean prevDepthMask;
    glGetIntegerv(GL_DEPTH_FUNC, &prevDepthFunc);
    glGetBooleanv(GL_DEPTH_WRITEMASK, &prevDepthMask);

    // ✅ ВИПРАВЛЕННЯ: ДОДАЄМО ЦІ ДВА РЯДКИ
    glDepthMask(GL_FALSE);  // Вимкнення запису в depth buffer
    glDepthFunc(GL_LEQUAL); // Skybox малюється тільки на найбільшій глибині

    // Використовуємо шейдер
    shader->Use();

    // Передаємо матриці в шейдер
    shader->SetMat4("view", view);
    shader->SetMat4("projection", projection);

    // Прив'язуємо текстуру неба
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, cubemap);
    shader->SetInt("skybox", 0);

    // Малюємо куб неба
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);

    // ✅ ВИПРАВЛЕННЯ: повертаємо попередній стан
    glDepthFunc(prevDepthFunc);
    glDepthMask(prevDepthMask);
}