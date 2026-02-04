#include "entities/Weapon.h"
#include "graphics/Renderer.h"
#include "graphics/Shader.h"
#include "loaders/AssetManager.h"
#include "loaders/ModelLoader.h"
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>

Weapon::Weapon() {
    std::cout << "Weapon constructor called" << std::endl;
}

Weapon::~Weapon() {
    std::cout << "Weapon destructor called" << std::endl;

    // Очищення ресурсів
    if (vao != 0) glDeleteVertexArrays(1, &vao);
    if (vbo != 0) glDeleteBuffers(1, &vbo);
    if (ebo != 0) glDeleteBuffers(1, &ebo);
}

void Weapon::Initialize() {
    std::cout << "Initializing weapon..." << std::endl;

    ModelLoader::LoadOBJ(modelPath, vao, vbo, vertexCount);

    SetScale(glm::vec3(0.1f));

    std::cout << "Weapon initialized successfully. VAO: " << vao
        << ", Vertex count: " << vertexCount << std::endl;
}

void Weapon::Update(float deltaTime) {
    // Базова логіка оновлення
    if (isShooting) {
        UpdateShootAnimation(deltaTime);
    }

    if (isReloading) {
        UpdateReloadAnimation(deltaTime);
    }

    if (isAiming) {
        UpdateAimAnimation(deltaTime);
    }

    UpdateRecoilAnimation(deltaTime);
    UpdateSwayAnimation(deltaTime);

    // Оновлюємо таймери ефектів
    if (muzzleFlashTimer > 0.0f) {
        muzzleFlashTimer -= deltaTime;
        if (muzzleFlashTimer < 0.0f) {
            muzzleFlashTimer = 0.0f;
        }
    }
}

void Weapon::UpdateWithCamera(const Camera& camera, float deltaTime) {
    // Оновлення з урахуванням камери
    Update(deltaTime);
    (void)camera;
}

void Weapon::Render(Renderer& renderer) {
    if (vao == 0 || vertexCount == 0) {
        std::cout << "Weapon VAO is not initialized!" << std::endl;
        return;
    }

    Shader* weaponShader = AssetManager::GetShader("weapon_color");
    if (!weaponShader) {
        std::cerr << "Weapon shader not found!" << std::endl;
        return;
    }

    glm::mat4 model(1.0f);
    model = glm::translate(model, glm::vec3(0.32f, -0.3f, -0.8f));
    model = glm::scale(model, glm::vec3(0.1f));

    if (currentRecoil > 0.0f) {
        model = glm::rotate(model, currentRecoil, glm::vec3(-1.0f, 0.0f, 0.0f));
    }

    weaponShader->Use();
    weaponShader->SetMat4("model", model);
    weaponShader->SetMat4("view", glm::mat4(1.0f));
    weaponShader->SetMat4("projection", renderer.GetProjection());
    weaponShader->SetVec3("objectColor", glm::vec3(0.6f, 0.6f, 0.6f));

    GLboolean depthWasEnabled = glIsEnabled(GL_DEPTH_TEST);
    GLboolean cullWasEnabled = glIsEnabled(GL_CULL_FACE);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);

    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
    glBindVertexArray(0);

    if (depthWasEnabled) {
        glEnable(GL_DEPTH_TEST);
    }
    if (cullWasEnabled) {
        glEnable(GL_CULL_FACE);
    }
}

bool Weapon::Shoot() {
    if (currentAmmo <= 0) {
        std::cout << "No ammo! Press R to reload." << std::endl;
        return false;
    }

    if (!isShooting && !isReloading) {
        currentAmmo--;
        isShooting = true;
        shootTimer = 0.0f;

        // Ефект віддачі
        currentRecoil = recoilAmount;

        std::cout << "Weapon fired! Ammo: " << currentAmmo << "/" << totalAmmo << std::endl;

        if (showMuzzleFlash) {
            CreateMuzzleFlash();
        }

        if (ejectShells) {
            CreateShellEjection();
        }

        return true;
    }

    return false;
}

void Weapon::Reload() {
    if (isReloading || currentAmmo == magazineSize) return;

    if (totalAmmo > 0) {
        isReloading = true;
        reloadTimer = 0.0f;
        std::cout << "Reloading..." << std::endl;
    }
    else {
        std::cout << "No ammo left!" << std::endl;
    }
}

void Weapon::Aim(bool aiming) {
    if (isAiming != aiming) {
        isAiming = aiming;
        aimTimer = 0.0f;
    }
}

// Приватні методи анімації
void Weapon::UpdateShootAnimation(float deltaTime) {
    shootTimer += deltaTime;
    if (shootTimer >= SHOOT_ANIMATION_TIME) {
        isShooting = false;
        shootTimer = 0.0f;
    }
}

void Weapon::UpdateRecoilAnimation(float deltaTime) {
    if (currentRecoil > 0.0f) {
        currentRecoil -= recoilRecovery * deltaTime;
        if (currentRecoil < 0.0f) {
            currentRecoil = 0.0f;
        }
    }
}

void Weapon::UpdateSwayAnimation(float deltaTime) {
    swayTimer += deltaTime * swaySpeed;
    // Можна додати ефект хитавиці:
    // glm::vec3 pos = GetPosition();
    // pos.y += sin(swayTimer) * swayAmount * 0.1f;
    // SetPosition(pos);
}

void Weapon::UpdateReloadAnimation(float deltaTime) {
    reloadTimer += deltaTime;
    if (reloadTimer >= RELOAD_TIME) {
        isReloading = false;

        // Перезарядка
        int needed = magazineSize - currentAmmo;
        int canLoad = std::min(needed, totalAmmo);
        totalAmmo -= canLoad;
        currentAmmo += canLoad;

        std::cout << "Reloaded! Ammo: " << currentAmmo << "/" << totalAmmo << std::endl;
    }
}

void Weapon::UpdateAimAnimation(float deltaTime) {
    aimTimer += deltaTime;
    float progress = std::min(aimTimer / AIM_TIME, 1.0f);

    if (isAiming) {
        // Плавний перехід до позиції прицілювання
        aimOffset.y = glm::mix(0.0f, 0.1f, progress);
    }
    else {
        // Повернення до нормальної позиції
        aimOffset.y = glm::mix(0.1f, 0.0f, progress);
    }
}

void Weapon::CreateMuzzleFlash() {
    muzzleFlashTimer = MUZZLE_FLASH_TIME;
    // Тут має бути створення графічного ефекту спалаху
    std::cout << "Muzzle flash created" << std::endl;
}

void Weapon::CreateShellEjection() {
    // Тут має бути створення ефекту викиду гільзи
    std::cout << "Shell ejected" << std::endl;
}