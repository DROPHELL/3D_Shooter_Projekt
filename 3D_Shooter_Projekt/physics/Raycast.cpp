#include "Raycast.h"

#include <glm/glm.hpp>
#include <algorithm>
#include <cmath>
#include <limits>

RaycastHit Raycast::Cast(
    const glm::vec3& origin,
    const glm::vec3& dir,
    float maxDist,
    const Collider& col
) {
    RaycastHit hit{};
    hit.hit = false;
    hit.distance = maxDist;

    /* ================= SPHERE ================= */

    if (col.type == ColliderType::Sphere) {
        glm::vec3 oc = origin - col.center;

        float a = glm::dot(dir, dir);
        float b = 2.0f * glm::dot(oc, dir);
        float c = glm::dot(oc, oc) - col.radius * col.radius;
        float disc = b * b - 4.0f * a * c;

        if (disc >= 0.0f) {
            float sqrtD = std::sqrt(disc);
            float t1 = (-b - sqrtD) / (2.0f * a);
            float t2 = (-b + sqrtD) / (2.0f * a);

            float t = (t1 > 0.0f) ? t1 : t2;

            if (t > 0.0f && t < maxDist) {
                hit.hit = true;
                hit.distance = t;
                hit.point = origin + dir * t;
                // Обчислюємо нормаль для сфери
                hit.normal = glm::normalize(hit.point - col.center);
            }
        }
    }

    /* ================= BOX (AABB) ================= */

    else if (col.type == ColliderType::Box) {
        glm::vec3 minB = col.center - col.halfSize;
        glm::vec3 maxB = col.center + col.halfSize;

        float tMin = 0.0f;
        float tMax = maxDist;

        float t0, t1;
        int normalAxis = -1;
        bool inside = true;

        // Перевірка кожної осі
        for (int i = 0; i < 3; i++) {
            if (std::abs(dir[i]) < 1e-6f) {
                // промінь паралельний до площини
                if (origin[i] < minB[i] || origin[i] > maxB[i]) {
                    inside = false;
                    break;
                }
            }
            else {
                float invD = 1.0f / dir[i];
                t0 = (minB[i] - origin[i]) * invD;
                t1 = (maxB[i] - origin[i]) * invD;

                if (t0 > t1) std::swap(t0, t1);

                if (t0 > tMin) {
                    tMin = t0;
                    normalAxis = i;
                }
                tMax = std::min(tMax, t1);

                if (tMin > tMax) {
                    inside = false;
                    break;
                }
            }
        }

        if (inside && tMin < maxDist) {
            hit.hit = true;
            hit.distance = tMin;
            hit.point = origin + dir * tMin;

            // Обчислюємо нормаль для куба
            if (normalAxis >= 0) {
                hit.normal = glm::vec3(0.0f);
                hit.normal[normalAxis] = (dir[normalAxis] < 0.0f) ? 1.0f : -1.0f;
            }
            else {
                hit.normal = glm::vec3(0.0f, 1.0f, 0.0f);
            }
        }
    }

    return hit;
}