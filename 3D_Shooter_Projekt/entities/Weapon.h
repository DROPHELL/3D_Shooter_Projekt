#pragma once
#include <string>
#include <iostream>
#include <ctime>
#include "Entity.h"
#include "core/camera.h"
#include <memory>
#include <vector>
#include <glm/glm.hpp>

// Forward declarations
class Shader;
class Renderer;

class Weapon : public Entity {
public:
    Weapon();
    ~Weapon() override;

    // Віртуальні функції з Entity (ОБОВ'ЯЗКОВО!)
    void Update(float deltaTime) override;
    void Render(Renderer& renderer) override;

    // Додаткові методи Weapon
    void Initialize();  // Без override - бо немає в Entity

    void UpdateWithCamera(const Camera& camera, float deltaTime);
    bool Shoot();
    void Reload();
    void Aim(bool aiming);

    // Налаштування
    void SetFPSCameraOffset(const glm::vec3& offset) { fpsOffset = offset; }
    void SetRecoilAmount(float amount) { recoilAmount = amount; }
    void SetSwayAmount(float amount) { swayAmount = amount; }

    // Гетери стану
    bool IsShooting() const { return isShooting; }
    bool IsReloading() const { return isReloading; }
    bool IsAiming() const { return isAiming; }
    int GetCurrentAmmo() const { return currentAmmo; }
    int GetMagazineSize() const { return magazineSize; }
    int GetTotalAmmo() const { return totalAmmo; }

    float GetRecoilKickPitch() const { return recoilAmount * 25.0f; }
    float GetRecoilKickYaw() const { return recoilAmount * 10.0f; }

    // Ефекти
    void SetMuzzleFlash(bool enable) { showMuzzleFlash = enable; }
    void SetShellEjection(bool enable) { ejectShells = enable; }

private:
    // Анімації
    void UpdateShootAnimation(float deltaTime);
    void UpdateRecoilAnimation(float deltaTime);
    void UpdateSwayAnimation(float deltaTime);
    void UpdateReloadAnimation(float deltaTime);
    void UpdateAimAnimation(float deltaTime);

    // Ефекти
    void CreateMuzzleFlash();
    void CreateShellEjection();

    // Графічні дані
    unsigned int vao = 0;
    unsigned int vbo = 0;
    unsigned int ebo = 0;
    int vertexCount = 0;

    // Ресурси
    std::shared_ptr<Shader> shader;

    // Параметри зброї
    glm::vec3 basePosition = glm::vec3(0.25f, -0.35f, -0.6f);
    glm::vec3 fpsOffset = glm::vec3(0.35f, -0.35f, -1.1f);
    glm::vec3 aimOffset = glm::vec3(0.0f, 0.0f, 0.0f);

    // Анімації
    bool isShooting = false;
    float shootTimer = 0.0f;
    const float SHOOT_ANIMATION_TIME = 0.1f;

    bool isReloading = false;
    float reloadTimer = 0.0f;
    const float RELOAD_TIME = 2.0f;

    bool isAiming = false;
    float aimTimer = 0.0f;
    const float AIM_TIME = 0.2f;

    // Віддача
    float recoilAmount = 0.05f;
    float recoilRecovery = 5.0f;
    float currentRecoil = 0.0f;
    glm::vec3 recoilRotation = glm::vec3(0.0f);

    // Хитавиця при русі
    float swayAmount = 0.01f;
    float swaySpeed = 2.0f;
    float swayTimer = 0.0f;

    // Боєзапас
    int currentAmmo = 30;
    int magazineSize = 30;
    int totalAmmo = 120;

    // Ефекти
    bool showMuzzleFlash = true;
    bool ejectShells = true;
    float muzzleFlashTimer = 0.0f;
    const float MUZZLE_FLASH_TIME = 0.05f;

    glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
    glm::vec3 cameraRight = glm::vec3(1.0f, 0.0f, 0.0f);
    glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

    // Модель
    std::string modelPath = "Assets/Models/Weapons/Pistol/Pistol02.obj";
};