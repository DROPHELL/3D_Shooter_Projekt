#include "Crosshair.h"
#include "../graphics/shader.h"
#include "../loaders/AssetManager.h"
#include <glad/glad.h>
#include <vector>
#include <cmath>
#include <iostream>

Crosshair::Crosshair() {
    // Конструктор
    Initialize();
}

Crosshair::~Crosshair() {
    if (vao != 0) glDeleteVertexArrays(1, &vao);
    if (vbo != 0) glDeleteBuffers(1, &vbo);
}

void Crosshair::Initialize() {
    UpdateGeometry();
    std::cout << "Crosshair initialized" << std::endl;
}

void Crosshair::UpdateGeometry() {
    // Очищаємо стару геометрію
    vertices.clear();

    // Створюємо нову геометрію в залежності від типу
    switch (type) {
    case Type::CROSS:
        CreateCrossGeometry();
        break;
    case Type::DOT:
        CreateDotGeometry();
        break;
    case Type::CIRCLE:
        CreateCircleGeometry();
        break;
    case Type::T_SHAPE:
        CreateTShapeGeometry();
        break;
    }

    // Оновлюємо OpenGL об'єкти
    if (vao == 0) {
        glGenVertexArrays(1, &vao);
        glGenBuffers(1, &vbo);
    }

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(float),
        vertices.data(),
        GL_STATIC_DRAW
    );

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(
        0, 2, GL_FLOAT, GL_FALSE,
        2 * sizeof(float),
        (void*)0
    );

    glBindVertexArray(0);
}

void Crosshair::CreateCrossGeometry() {
    // Простий хрест (4 точки для 2 ліній)
    vertices = {
        -size,  0.0f,   // Лінія 1 - початок
         size,  0.0f,   // Лінія 1 - кінець
         0.0f, -size,   // Лінія 2 - початок
         0.0f,  size    // Лінія 2 - кінець
    };
}

void Crosshair::CreateDotGeometry() {
    // Точка (маленький квадрат)
    float dotSize = size * 0.3f;
    vertices = {
        -dotSize, -dotSize,
         dotSize, -dotSize,
         dotSize,  dotSize,

         dotSize,  dotSize,
        -dotSize,  dotSize,
        -dotSize, -dotSize
    };
}

void Crosshair::CreateCircleGeometry() {
    // Коло (приблизно через трикутники)
    const int segments = 16;
    const float radius = size * 0.5f;

    for (int i = 0; i < segments; i++) {
        float angle1 = 2.0f * 3.14159f * i / segments;
        float angle2 = 2.0f * 3.14159f * (i + 1) / segments;

        // Центр
        vertices.push_back(0.0f);
        vertices.push_back(0.0f);

        // Точка 1
        vertices.push_back(std::cos(angle1) * radius);
        vertices.push_back(std::sin(angle1) * radius);

        // Точка 2
        vertices.push_back(std::cos(angle2) * radius);
        vertices.push_back(std::sin(angle2) * radius);
    }
}

void Crosshair::CreateTShapeGeometry() {
    // T-подібний приціл
    float halfSize = size * 0.5f;
    vertices = {
        // Вертикальна лінія
        0.0f, -size,
        0.0f,  0.0f,

        // Горизонтальна лінія
        -halfSize, 0.0f,
         halfSize, 0.0f
    };
}

void Crosshair::Render(Renderer& renderer) {
    if (!isVisible || vao == 0) return;

    // Зберігаємо поточний стан OpenGL
    GLint prevProgram;
    glGetIntegerv(GL_CURRENT_PROGRAM, &prevProgram);

    GLboolean prevDepthTest;
    glGetBooleanv(GL_DEPTH_TEST, &prevDepthTest);

    // Налаштування для 2D рендерингу
    glDisable(GL_DEPTH_TEST);

    // Отримуємо шейдер
    try {
        // ТИМЧАСОВЕ РІШЕННЯ: використовуємо наявний шейдер
        Shader* shader = AssetManager::GetShader("ui_solid");
        if (!shader) {
            shader = AssetManager::GetShader("phong"); // fallback
        }

        if (!shader) {
            std::cout << "No shader available for crosshair!" << std::endl;
            return;
        }

        shader->Bind();

        // Встановлюємо колір
        shader->SetVec3("color", color);

        // Встановлюємо товщину лінії
        glLineWidth(thickness);

        // Рендеримо
        glBindVertexArray(vao);

        if (type == Type::DOT) {
            // Для точки використовуємо трикутники
            glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(vertices.size() / 2));
        }
        else if (type == Type::CIRCLE) {
            // Для кола - трикутники
            const int segments = 16;
            glDrawArrays(GL_TRIANGLES, 0, segments * 3);
        }
        else {
            // Для лінійних типів - лінії
            glDrawArrays(GL_LINES, 0, static_cast<GLsizei>(vertices.size() / 2));
        }

        glBindVertexArray(0);

    }
    catch (const std::exception& e) {
        std::cout << "Crosshair shader error: " << e.what() << std::endl;
    }

    // Відновлюємо стан OpenGL
    if (prevDepthTest) glEnable(GL_DEPTH_TEST);
    if (prevProgram != 0) glUseProgram(prevProgram);
}