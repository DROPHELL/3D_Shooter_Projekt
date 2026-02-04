#pragma once
#include <glm/glm.hpp>
#include <vector>

// Простий клас прицілу без успадкування
class Crosshair {
public:
    Crosshair();
    ~Crosshair();

    // Основні функції
    void Initialize();
    void Render(class Renderer& renderer);

    // Налаштування
    void SetColor(const glm::vec3& color) { this->color = color; }
    void SetSize(float size) { this->size = size; UpdateGeometry(); }
    void SetThickness(float thickness) { this->thickness = thickness; }
    void SetVisible(bool visible) { isVisible = visible; }
    bool IsVisible() const { return isVisible; }

    // Типи прицілу
    enum class Type {
        CROSS,       // Простий хрест
        DOT,         // Точка
        CIRCLE,      // Коло
        T_SHAPE      // T-подібний
    };

    void SetType(Type type) {
        this->type = type;
        UpdateGeometry();
    }

private:
    unsigned int vao = 0;
    unsigned int vbo = 0;

    // Параметри
    glm::vec3 color = glm::vec3(1.0f, 1.0f, 1.0f); // Білий
    float size = 0.02f;
    float thickness = 2.0f;
    Type type = Type::CROSS;
    bool isVisible = true;

    // Геометрія
    std::vector<float> vertices;

    void UpdateGeometry();
    void CreateCrossGeometry();
    void CreateDotGeometry();
    void CreateCircleGeometry();
    void CreateTShapeGeometry();
};