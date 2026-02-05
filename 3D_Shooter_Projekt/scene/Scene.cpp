#include "Scene.h"
#include "entities/Entity.h"
#include "entities/Enemy.h"
#include <glm/glm.hpp>
#include <limits>
#include <algorithm>
#include "graphics/Renderer.h"
#include <iostream>

namespace {
    bool RayBoxHit(const glm::vec3& origin, const glm::vec3& dir,
        const glm::vec3& center, const glm::vec3& halfSize, float& outT) {
        glm::vec3 min = center - halfSize;
        glm::vec3 max = center + halfSize;

        glm::vec3 invDir = 1.0f / dir;
        glm::vec3 t1 = (min - origin) * invDir;
        glm::vec3 t2 = (max - origin) * invDir;

        glm::vec3 tmin = glm::min(t1, t2);
        glm::vec3 tmax = glm::max(t1, t2);

        float tminVal = std::max({ tmin.x, tmin.y, tmin.z });
        float tmaxVal = std::min({ tmax.x, tmax.y, tmax.z });

        if (tmaxVal < 0.0f || tminVal > tmaxVal) {
            return false;
        }

        outT = tminVal > 0.0f ? tminVal : tmaxVal;
        return outT > 0.0f;
    }

    bool RaySphereHit(const glm::vec3& origin, const glm::vec3& dir,
        const glm::vec3& center, float radius, float& outT) {
        glm::vec3 oc = origin - center;
        float a = glm::dot(dir, dir);
        float b = 2.0f * glm::dot(oc, dir);
        float c = glm::dot(oc, oc) - radius * radius;
        float discriminant = b * b - 4.0f * a * c;
        if (discriminant < 0.0f) {
            return false;
        }

        float sqrtDisc = std::sqrt(discriminant);
        float t1 = (-b - sqrtDisc) / (2.0f * a);
        float t2 = (-b + sqrtDisc) / (2.0f * a);
        outT = (t1 > 0.0f) ? t1 : t2;
        return outT > 0.0f;
    }
}

RaycastEnemyResult Scene::RaycastEnemy(const glm::vec3& origin, const glm::vec3& direction) {
    RaycastEnemyResult result;
    float closestT = std::numeric_limits<float>::max();
    glm::vec3 dir = glm::normalize(direction);

    for (auto& entity : entities) {
        auto* enemy = dynamic_cast<Enemy*>(entity.get());
        if (!enemy || !enemy->IsAlive()) {
            continue;
        }

        glm::vec3 scale = enemy->GetScale();
        glm::vec3 basePos = enemy->GetPosition();

        glm::vec3 bodyCenter = basePos + glm::vec3(0.0f, 0.9f * scale.y, 0.0f);
        glm::vec3 bodyHalf = glm::vec3(0.35f, 0.9f, 0.25f) * scale;
        glm::vec3 headCenter = basePos + glm::vec3(0.0f, 1.6f * scale.y, 0.0f);
        float headRadius = 0.25f * std::max({ scale.x, scale.y, scale.z });

        float tHead = 0.0f;
        if (RaySphereHit(origin, dir, headCenter, headRadius, tHead) && tHead < closestT) {
            closestT = tHead;
            result.enemy = enemy;
            result.headshot = true;
        }

        float tBody = 0.0f;
        if (RayBoxHit(origin, dir, bodyCenter, bodyHalf, tBody) && tBody < closestT) {
            closestT = tBody;
            result.enemy = enemy;
            result.headshot = false;
        }
    }

    return result;
}

void Scene::Update(float dt) {
    for (auto& entity : entities) {
        entity->Update(dt);
    }

    int enemyCount = 0;
    for (auto& entity : entities) {
        if (dynamic_cast<Enemy*>(entity.get())) {
            ++enemyCount;
        }
    }
}


void Scene::Render(Renderer& renderer) {
  
    for (auto& entity : entities) {
        entity->Render(renderer);
    }
}