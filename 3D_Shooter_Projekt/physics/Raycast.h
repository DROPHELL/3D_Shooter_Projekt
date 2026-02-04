#pragma once
#include <glm/glm.hpp>
#include "Collider.h"

struct RaycastHit {
    bool hit = false;
    float distance = 0.0f;
    glm::vec3 point{ 0.0f };
    glm::vec3 normal{ 0.0f, 1.0f, 0.0f }; // 🔴 ДОДАНО нормаль!
};

class Raycast {
public:
    Raycast() = delete;
    ~Raycast() = delete;

    static RaycastHit Cast(
        const glm::vec3& origin,
        const glm::vec3& direction, // ⚠️ must be normalized
        float maxDistance,
        const Collider& collider
    );
};