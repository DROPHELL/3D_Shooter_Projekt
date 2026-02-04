#include "Physics.h"
#include <iostream>
#include <algorithm>
#include <cmath>  // 🔴 Додано для sqrt

Physics::Physics() {
    std::cout << "Physics system created" << std::endl;
}

Physics::~Physics() {
    std::cout << "Physics system destroyed" << std::endl;
}

void Physics::Initialize() {
    objects.clear();
    std::cout << "Physics system initialized" << std::endl;
}

void Physics::Update(float deltaTime) {
    // Просте оновлення фізики
    for (auto& obj : objects) {
        if (!obj.isStatic) {
            // Застосовуємо гравітацію
            obj.velocity += gravity * deltaTime;

            // Рухаємо об'єкт
            obj.collider.center += obj.velocity * deltaTime;

            // Проста перевірка колізій з землею (Y=0)
            if (obj.collider.center.y - obj.collider.radius < 0.0f) {
                obj.collider.center.y = obj.collider.radius;
                obj.velocity.y = 0.0f;
            }
        }
    }
}

void Physics::AddCollider(const Collider& collider, void* owner) {
    PhysicsObject obj;
    obj.collider = collider;
    obj.owner = owner;
    obj.velocity = glm::vec3(0.0f);
    obj.isStatic = (owner == nullptr); // Статичні об'єкти не рухаються

    objects.push_back(obj);
    std::cout << "Collider added to physics system" << std::endl;
}

void Physics::RemoveCollider(void* owner) {
    objects.erase(
        std::remove_if(objects.begin(), objects.end(),
            [owner](const PhysicsObject& obj) {
                return obj.owner == owner;
            }),
        objects.end()
    );
}

RaycastResult Physics::Raycast(const glm::vec3& start,
    const glm::vec3& direction,
    float maxDistance) {
    RaycastResult result;
    result.distance = maxDistance;

    glm::vec3 dir = glm::normalize(direction);

    // Перевіряємо всі об'єкти
    for (const auto& obj : objects) {
        float t = maxDistance;
        bool hit = false;
        glm::vec3 normal(0.0f, 1.0f, 0.0f);

        if (obj.collider.type == ColliderType::Sphere) {
            hit = RaySphereIntersect(start, dir,
                obj.collider.center,
                obj.collider.radius, t);
            if (hit) {
                normal = glm::normalize((start + dir * t) - obj.collider.center);
            }
        }
        else if (obj.collider.type == ColliderType::Box) {
            hit = RayBoxIntersect(start, dir,
                obj.collider.center,
                obj.collider.halfSize, t, normal);
        }

        if (hit && t < result.distance && t > 0.0f) {
            result.hit = true;
            result.distance = t;
            result.point = start + dir * t;
            result.normal = normal;
            result.hitObject = obj.owner;
        }
    }

    // Перевірка землі (Y=0)
    if (dir.y < 0.0f) {
        float t = -start.y / dir.y;
        if (t > 0.0f && t < result.distance) {
            result.hit = true;
            result.distance = t;
            result.point = start + dir * t;
            result.normal = glm::vec3(0.0f, 1.0f, 0.0f);
            result.hitObject = nullptr; // Земля
        }
    }

    return result;
}

bool Physics::RaySphereIntersect(const glm::vec3& start, const glm::vec3& dir,
    const glm::vec3& center, float radius,
    float& t) const {
    glm::vec3 oc = start - center;
    float a = glm::dot(dir, dir);
    float b = 2.0f * glm::dot(oc, dir);
    float c = glm::dot(oc, oc) - radius * radius;

    float discriminant = b * b - 4 * a * c;

    if (discriminant < 0) {
        return false;
    }

    float sqrtDisc = std::sqrt(discriminant);  // 🔴 Виправлено: std::sqrt замість sqrt
    float t1 = (-b - sqrtDisc) / (2.0f * a);
    float t2 = (-b + sqrtDisc) / (2.0f * a);

    t = (t1 > 0.0f) ? t1 : t2;
    return t > 0.0f;
}

bool Physics::RayBoxIntersect(const glm::vec3& start, const glm::vec3& dir,
    const glm::vec3& center, const glm::vec3& halfSize,
    float& t, glm::vec3& normal) const {
    glm::vec3 min = center - halfSize;
    glm::vec3 max = center + halfSize;

    glm::vec3 invDir = 1.0f / dir;
    glm::vec3 t1 = (min - start) * invDir;
    glm::vec3 t2 = (max - start) * invDir;

    glm::vec3 tmin = glm::min(t1, t2);
    glm::vec3 tmax = glm::max(t1, t2);

    float tminVal = glm::max(glm::max(tmin.x, tmin.y), tmin.z);
    float tmaxVal = glm::min(glm::min(tmax.x, tmax.y), tmax.z);

    if (tmaxVal < 0 || tminVal > tmaxVal) {
        return false;
    }

    t = tminVal;

    // Обчислюємо нормаль
    if (tmin.x > tmin.y && tmin.x > tmin.z) {
        normal = glm::vec3(invDir.x < 0 ? 1.0f : -1.0f, 0.0f, 0.0f);
    }
    else if (tmin.y > tmin.z) {
        normal = glm::vec3(0.0f, invDir.y < 0 ? 1.0f : -1.0f, 0.0f);
    }
    else {
        normal = glm::vec3(0.0f, 0.0f, invDir.z < 0 ? 1.0f : -1.0f);
    }

    return true;
}

bool Physics::CheckCollision(const Collider& a, const Collider& b) {
    if (a.type == ColliderType::Sphere && b.type == ColliderType::Sphere) {
        // Sphere-Sphere
        float distance = glm::distance(a.center, b.center);
        return distance < (a.radius + b.radius);
    }
    else if (a.type == ColliderType::Box && b.type == ColliderType::Box) {
        // Box-Box (AABB)
        glm::vec3 amin = a.center - a.halfSize;
        glm::vec3 amax = a.center + a.halfSize;
        glm::vec3 bmin = b.center - b.halfSize;
        glm::vec3 bmax = b.center + b.halfSize;

        return (amin.x <= bmax.x && amax.x >= bmin.x) &&
            (amin.y <= bmax.y && amax.y >= bmin.y) &&
            (amin.z <= bmax.z && amax.z >= bmin.z);
    }

    // Для спрощення, інші типи колізій не реалізовані
    return false;
}