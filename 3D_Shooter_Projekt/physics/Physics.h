#pragma once
#include <string>
#include <iostream>
#include <ctime>
#include <glm/glm.hpp>
#include <vector>
#include "Collider.h"

struct RaycastResult {
    bool hit = false;
    glm::vec3 point = glm::vec3(0.0f);
    glm::vec3 normal = glm::vec3(0.0f, 1.0f, 0.0f);
    float distance = 0.0f;
    void* hitObject = nullptr;
};

class Physics {
public:
    Physics();
    ~Physics();

    void Initialize();
    void Update(float deltaTime);

    // Raycast
    RaycastResult Raycast(const glm::vec3& start,
        const glm::vec3& direction,
        float maxDistance = 100.0f);

    // Додавання/видалення коллайдерів
    void AddCollider(const Collider& collider, void* owner = nullptr);
    void RemoveCollider(void* owner);

    // Перевірка колізій
    bool CheckCollision(const Collider& a, const Collider& b);

    // Гравітація
    void SetGravity(const glm::vec3& gravity) { this->gravity = gravity; }
    glm::vec3 GetGravity() const { return gravity; }

private:
    struct PhysicsObject {
        Collider collider;
        void* owner;
        glm::vec3 velocity;
        bool isStatic;
    };

    std::vector<PhysicsObject> objects;
    glm::vec3 gravity = glm::vec3(0.0f, -9.81f, 0.0f);

    // Приватні методи
    bool RaySphereIntersect(const glm::vec3& start, const glm::vec3& dir,
        const glm::vec3& center, float radius,
        float& t) const;
    bool RayBoxIntersect(const glm::vec3& start, const glm::vec3& dir,
        const glm::vec3& center, const glm::vec3& halfSize,
        float& t, glm::vec3& normal) const;
};