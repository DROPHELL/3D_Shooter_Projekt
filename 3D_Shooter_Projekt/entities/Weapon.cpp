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

    
    if (vao != 0) glDeleteVertexArrays(1, &vao);
    if (vbo != 0) glDeleteBuffers(1, &vbo);
    if (ebo != 0) glDeleteBuffers(1, &ebo);
}

void Weapon::Initialize() {
    std::cout << "Initializing weapon..." << std::endl;

    ModelLoader::LoadOBJ(modelPath, vao, vbo, vertexCount);

    std::cout << "Weapon initialized successfully. VAO: " << vao
        << ", Vertex count: " << vertexCount << std::endl;
}

void Weapon::Update(float deltaTime) {
   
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

    
    if (muzzleFlashTimer > 0.0f) {
        muzzleFlashTimer -= deltaTime;
        if (muzzleFlashTimer < 0.0f) {
            muzzleFlashTimer = 0.0f;
        }
    }
}

void Weapon::UpdateWithCamera(const Camera& camera, float deltaTime) {
  
    Update(deltaTime);
    currentRecoil = 0.0f;
    swayOffset = glm::vec3(0.0f);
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

    glm::mat4 weaponModel = BuildFPSModelMatrix(true);

    weaponShader->Use();
    glm::mat4 weaponView = glm::mat4(1.0f);
    weaponShader->SetMat4("model", weaponModel);
    weaponShader->SetMat4("view", weaponView);
    weaponShader->SetMat4("projection", renderer.GetProjection());
    weaponShader->SetVec3("objectColor", glm::vec3(0.6f, 0.6f, 0.6f));

    GLboolean depthWasEnabled = glIsEnabled(GL_DEPTH_TEST);
    GLboolean cullWasEnabled = glIsEnabled(GL_CULL_FACE);
    GLboolean depthMaskWasEnabled;
    glGetBooleanv(GL_DEPTH_WRITEMASK, &depthMaskWasEnabled);

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glDepthMask(GL_TRUE);

    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
    glBindVertexArray(0);

    renderer.RegisterDrawCall(static_cast<uint32_t>(vertexCount),
        static_cast<uint32_t>(vertexCount / 3));


    glDepthMask(depthMaskWasEnabled);
    if (!depthWasEnabled) {
        glDisable(GL_DEPTH_TEST);
    }
    if (cullWasEnabled) {
        glEnable(GL_CULL_FACE);
    }
}

glm::mat4 Weapon::GetFPSAttachmentMatrix() const {
    return BuildFPSModelMatrix(false);
}

glm::mat4 Weapon::BuildFPSModelMatrix(bool includeScale) const {
    glm::mat4 model(1.0f);
    model = glm::translate(
        model,
        glm::vec3(0.35f, -0.45f, -1.0f) + aimOffset + swayOffset
    );

    if (currentRecoil > 0.0f) {
        model = glm::rotate(model, currentRecoil, glm::vec3(-1.0f, 0.0f, 0.0f));
    }

    if (includeScale) {
        model = glm::scale(model, glm::vec3(0.15f));
    }

    return model;
}

bool Weapon::Shoot() {
    std::cout << "[Shoot] called\n";
    std::cout << " ammo=" << currentAmmo
        << " isReloading=" << isReloading
        << " shootTimer=" << shootTimer << "\n";

    if (currentAmmo <= 0) {
        std::cout << "BLOCK: no ammo\n";
        std::cout << "No ammo! Press R to reload." << std::endl;
        return false;
    }

    if (!isShooting && !isReloading) {
        currentAmmo--;
        isShooting = true;
        shootTimer = 0.0f;

        
        currentRecoil = recoilAmount;

        std::cout << "Weapon fired! Ammo: " << currentAmmo << "/" << totalAmmo << std::endl;

        if (showMuzzleFlash) {
            CreateMuzzleFlash();
        }

        if (ejectShells) {
            CreateShellEjection();
        }

        std::cout << "SHOT ALLOWED\n";
        return true;
    }

    if (isReloading) {
        std::cout << "BLOCK: reloading\n";
    }
    if (isShooting) {
        std::cout << "BLOCK: cooldown\n";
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
    swayOffset.x = std::sin(swayTimer) * swayAmount;
    swayOffset.y = std::cos(swayTimer * 0.8f) * swayAmount * 0.6f;
}

void Weapon::UpdateReloadAnimation(float deltaTime) {
    reloadTimer += deltaTime;
    if (reloadTimer >= RELOAD_TIME) {
        isReloading = false;

        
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
       
        aimOffset.y = glm::mix(0.0f, 0.1f, progress);
    }
    else {
       
        aimOffset.y = glm::mix(0.1f, 0.0f, progress);
    }
}

void Weapon::CreateMuzzleFlash() {
    muzzleFlashTimer = MUZZLE_FLASH_TIME;
  
    std::cout << "Muzzle flash created" << std::endl;
}

void Weapon::CreateShellEjection() {
    
    std::cout << "Shell ejected" << std::endl;
}