#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

struct Transform {
    glm::vec3 position{ 0.0f };
    glm::vec3 rotation{ 0.0f }; // pitch (x), yaw (y), roll (z)
    glm::vec3 scale{ 1.0f };

    /* ---------- MATRIX ---------- */

    glm::mat4 GetMatrix() const {
        glm::mat4 m(1.0f);
        m = glm::translate(m, position);

        m = glm::rotate(m, glm::radians(rotation.y), { 0,1,0 }); // yaw
        m = glm::rotate(m, glm::radians(rotation.x), { 1,0,0 }); // pitch
        m = glm::rotate(m, glm::radians(rotation.z), { 0,0,1 }); // roll

        m = glm::scale(m, scale);
        return m;
    }

    /* ---------- DIRECTIONS ---------- */

    glm::vec3 Forward() const {
        float yaw = glm::radians(rotation.y);
        float pitch = glm::radians(rotation.x);

        return glm::normalize(glm::vec3{
            cos(pitch) * sin(yaw),
            sin(pitch),
            cos(pitch) * cos(yaw)
            });
    }

    glm::vec3 Right() const {
        return glm::normalize(glm::cross(Forward(), { 0,1,0 }));
    }

    glm::vec3 Up() const {
        return glm::normalize(glm::cross(Right(), Forward()));
    }
};