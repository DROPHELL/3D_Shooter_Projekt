#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "scene/Transform.h"

// Forward declarations (ВАЖЛИВО!)
class Renderer;
class Shader;
struct RaycastResult;

class Entity {
public:
    Entity();
    virtual ~Entity() = default;

    // ОНОВЛЕНО: Render приймає Renderer&, а не Shader&!
    virtual void Update(float deltaTime) = 0;
    virtual void Render(Renderer& renderer) = 0;

    // Видалено: Initialize() - не обов'язковий
    // virtual void Initialize() = 0; // НЕ ΤРЕБА!

    // Трансформації
    void SetPosition(const glm::vec3& pos);
    void SetRotation(const glm::vec3& rot);
    void SetScale(const glm::vec3& scl);

    glm::vec3 GetPosition() const;
    glm::vec3 GetRotation() const;
    glm::vec3 GetScale() const;

    // Матриця моделі
    glm::mat4 GetModelMatrix() const;

    Transform& GetTransform() { return transform; }
    const Transform& GetTransform() const { return transform; }

    virtual void OnHit(const RaycastResult& hit) { (void)hit; }

protected:
    Transform transform;
};