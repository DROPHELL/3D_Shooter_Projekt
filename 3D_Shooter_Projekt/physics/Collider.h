#pragma once
#include <glm/glm.hpp>

enum class ColliderType {
    Box,
    Sphere
};

struct Collider {
    ColliderType type = ColliderType::Box;

    glm::vec3 center{ 0.0f };

    // Box
    glm::vec3 halfSize{ 0.5f };

    // Sphere
    float radius = 0.5f;

    /* ---------- FACTORIES ---------- */

    static Collider Box(
        const glm::vec3& center,
        const glm::vec3& halfSize
    ) {
        Collider c;
        c.type = ColliderType::Box;
        c.center = center;
        c.halfSize = halfSize;
        c.radius = 0.0f; // 🔒 безпечно
        return c;
    }

    static Collider Sphere(
        const glm::vec3& center,
        float radius
    ) {
        Collider c;
        c.type = ColliderType::Sphere;
        c.center = center;
        c.radius = radius;
        c.halfSize = glm::vec3(0.0f); // 🔒 безпечно
        return c;
    }
};