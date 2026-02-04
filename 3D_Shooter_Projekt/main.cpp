#include <iostream>
#include <memory>
#include <random>
#include <algorithm>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "core/Window.h"
#include "core/Input.h"
#include "core/Time.h"
#include "core/camera.h"

#include "graphics/Renderer.h"
#include "graphics/skybox.h"
#include "graphics/Texture.h" // <- ADDED

#include "scene/Scene.h"

#include "entities/ground.h"
#include "entities/Bullet.h"
#include "entities/Cottage.h"
#include "entities/Player.h"
#include "entities/VegetationEntity.h"
#include "entities/Tree.h"
#include "entities/Weapon.h"
#include "entities/Entity.h"

#include "ui/Crosshair.h"
#include "ui/AmmoHud.h"

#include "loaders/AssetManager.h"
#include "physics/Physics.h"

int main() {
    try {
        std::cout << "=== 3D FPS Shooter ===" << std::endl;
        std::cout << "Initializing..." << std::endl;

        /* ================= WINDOW & OPENGL ================= */
        Window window(1280, 720, "3D Shooter");
        std::cout << "Window created" << std::endl;

        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
            throw std::runtime_error("Failed to init GLAD");
        std::cout << "GLAD initialized" << std::endl;

        // OpenGL налаштування
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        glEnable(GL_FRAMEBUFFER_SRGB);
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

        // FPS миша
        glfwSetInputMode(window.GetNativeWindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);

        /* ================= СИСТЕМИ ================= */
        Input::Init(window.GetNativeWindow());
        Renderer renderer;
        Scene scene;
        Physics physicsWorld;

        Camera camera({ 0.0f, 1.7f, 5.0f });
        camera.SetMovementSpeed(5.0f);
        camera.SetMouseSensitivity(0.1f);

        std::cout << "Core systems initialized" << std::endl;

        /* ================= ЗАВАНТАЖЕННЯ РЕСУРСІВ ================= */
        AssetManager::Init();
        std::cout << "Assets loaded" << std::endl;

        /* ================= СВІТ ================= */

        // 1. ЗЕМЛЯ
        auto& ground = scene.CreateEntity<Ground>();
        ground.Initialize();

        // Assign textures loaded by AssetManager.
        // AssetManager owns the Texture instances; provide non-owning shared_ptr wrappers
        // (empty deleter) so Ground can store references without taking ownership.
        ground.SetTextures(
            AssetManager::GetTexture("ground_blend") ? std::shared_ptr<Texture>(AssetManager::GetTexture("ground_blend"), [](Texture*){}) : std::shared_ptr<Texture>(),
            AssetManager::GetTexture("ground_dirt")  ? std::shared_ptr<Texture>(AssetManager::GetTexture("ground_dirt"),  [](Texture*){}) : std::shared_ptr<Texture>(),
            AssetManager::GetTexture("ground_grass") ? std::shared_ptr<Texture>(AssetManager::GetTexture("ground_grass"), [](Texture*){}) : std::shared_ptr<Texture>(),
            AssetManager::GetTexture("ground_path")  ? std::shared_ptr<Texture>(AssetManager::GetTexture("ground_path"),  [](Texture*){}) : std::shared_ptr<Texture>(),
            AssetManager::GetTexture("ground_mud")   ? std::shared_ptr<Texture>(AssetManager::GetTexture("ground_mud"),   [](Texture*){}) : std::shared_ptr<Texture>(),
            AssetManager::GetTexture("grass_flowers") ? std::shared_ptr<Texture>(AssetManager::GetTexture("grass_flowers"), [](Texture*){}) : std::shared_ptr<Texture>()
        );

        // ✅ Ensure ground diffuse textures repeat; blend map clamps
        auto setRepeat = [](Texture* tex) {
            if (tex) {
                tex->SetWrapMode(GL_REPEAT, GL_REPEAT);
            }
        };

        auto setClamp = [](Texture* tex) {
            if (tex) {
                tex->SetWrapMode(GL_CLAMP_TO_EDGE, GL_CLAMP_TO_EDGE);
            }
        };

        setRepeat(AssetManager::GetTexture("ground_grass"));
        setRepeat(AssetManager::GetTexture("ground_dirt"));
        setRepeat(AssetManager::GetTexture("ground_path"));
        setRepeat(AssetManager::GetTexture("ground_mud"));
        setClamp(AssetManager::GetTexture("ground_blend"));

                                                                                                                                                                                // Visual tuning
        ground.SetTextureScale(20.0f);
        ground.SetUseMultipleTextures(true);

        ground.SetPosition(glm::vec3(0.0f, 0.0f, 0.0f));
        ground.SetScale(glm::vec3(1.0f));
        std::cout << "Ground created" << std::endl;

        // 2. ГРАВЕЦЬ
        auto& player = scene.CreateEntity<Player>(camera);
        player.SetGround(&ground);
        (void)player;

        // 2.5 БУДИНОК
        auto& cottage = scene.CreateEntity<Cottage>();
        cottage.Initialize();
        cottage.SetScale(glm::vec3(0.5f));
        float cx = 0.0f;
        float cz = -20.0f;
        float cy = ground.GetHeightAt(cx, cz);
        cottage.SetPosition({ cx, cy, cz });
        cottage.SetRotation(glm::vec3(0.0f, 0.0f, 0.0f));
        glm::vec3 cottageHalfSize = cottage.GetHalfSize();
        physicsWorld.AddCollider(
            Collider::Box(cottage.GetPosition() + glm::vec3(0.0f, cottageHalfSize.y, 0.0f),
                cottageHalfSize),
            &cottage
        );

        player.SetPosition({
            cottage.GetPosition().x,
            cottage.GetPosition().y + 1.7f,
            cottage.GetPosition().z + cottageHalfSize.z + 3.0f
        });

        // 3. ДЕРЕВА
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<> posDist(-150.0, 150.0);
        std::uniform_real_distribution<float> scaleDist(0.1f, 0.13f);
        std::uniform_real_distribution<float> recoilYawDist(-1.0f, 1.0f);
        std::vector<Bullet*> bullets;

        std::uniform_int_distribution<int> treeVariantDist(0, 1);
        std::uniform_real_distribution<float> treeScaleVar(0.9f, 1.0f);

        std::uniform_real_distribution<float> grassScaleDist(0.6f, 1.4f);
        std::uniform_int_distribution<int> foliageTypeDist(0, 2);

        for (int i = 0; i < 20; i++) {
            auto& tree = scene.CreateEntity<Tree>();
            if (treeVariantDist(gen) == 0) {
                tree.SetModelPath("Assets/Models/Trees/tree5/pinet1.obj");
                tree.SetTexturePath("Assets/Models/Trees/tree5/pinet1.png");
            }
            else {
                tree.SetModelPath("Assets/Models/Trees/tree5/pinet2.obj");
                tree.SetTexturePath("Assets/Models/Trees/tree5/pinet2.png");
            }
            tree.Initialize();
            float scale = scaleDist(gen) * treeScaleVar(gen);
            tree.SetScale(glm::vec3(scale));
            tree.SetCollisionRadius(1.2f * scale);
            tree.SetCollisionHeight(5.0f * scale);

            float x = 0.0f;
            float z = 0.0f;
            float groundY = 0.0f;
            bool placed = false;
            float radius = tree.GetCollisionRadius();

            for (int attempt = 0; attempt < 40; ++attempt) {
                x = static_cast<float>(posDist(gen));
                z = static_cast<float>(posDist(gen));
                if (ground.IsRoadAt(x, z)) {
                    continue;
                }
                float h0 = ground.GetHeightAt(x, z);
                float h1 = ground.GetHeightAt(x + radius, z);
                float h2 = ground.GetHeightAt(x - radius, z);
                float h3 = ground.GetHeightAt(x, z + radius);
                float h4 = ground.GetHeightAt(x, z - radius);
                groundY = std::min({ h0, h1, h2, h3, h4 });
                placed = true;
                break;
            }

            if (!placed) {
                continue;
            }

            float treeHeight = tree.GetCollisionHeight();
            float groundOffset = treeHeight * 0.5f;

            float sink = std::max(0.1f, radius * 0.15f);
            tree.SetPosition({
                x,
                groundY + groundOffset - sink,
                z
            });
            tree.SetRotation(glm::vec3(0.0f, static_cast<float>(rand()) / RAND_MAX * 360.0f, 0.0f));

            // Колайдер для дерева
            physicsWorld.AddCollider(
                Collider::Sphere(tree.GetPosition() + glm::vec3(0.0f, tree.GetCollisionHeight() * 0.5f, 0.0f),
                    tree.GetCollisionRadius()),
                &tree
            );
        }
        std::cout << "Trees created" << std::endl;

        // 4. ТРАВА
        for (int i = 0; i < 800; ++i) {
            float x = 0.0f;
            float z = 0.0f;
            float groundY = 0.0f;
            bool placed = false;

            for (int attempt = 0; attempt < 15; ++attempt) {
                x = static_cast<float>(posDist(gen));
                z = static_cast<float>(posDist(gen));
                if (ground.IsRoadAt(x, z)) {
                    continue;
                }
                groundY = ground.GetHeightAt(x, z);
                placed = true;
                break;
            }

            if (!placed) {
                continue;
            }

            const char* foliageTexture = "Assets/Textures/foliage/grass_blades.png";
            int foliageType = foliageTypeDist(gen);
            if (foliageType == 1) {
                foliageTexture = "Assets/Textures/foliage/fern.png";
            }
            else if (foliageType == 2) {
                foliageTexture = "Assets/Textures/foliage/flower.png";
            }

            auto& grass = scene.CreateEntity<VegetationEntity>(foliageTexture);
            grass.SetPosition({ x, groundY, z });

            float scale = grassScaleDist(gen);
            grass.SetScale(glm::vec3(scale, scale, scale));
            grass.SetRotation(glm::vec3(0.0f, static_cast<float>(rand()) / RAND_MAX * 360.0f, 0.0f));
        }

        /* ================= НЕБО ================= */
        Skybox* skybox = nullptr;
        try {
            skybox = new Skybox();
            skybox->Initialize();
            std::cout << "Skybox created" << std::endl;
        }
        catch (const std::exception& e) {
            std::cout << "Failed to create skybox: " << e.what() << std::endl;
            delete skybox;
            skybox = nullptr;
        }

        /* ================= ПРИЦІЛ ================= */
        Crosshair* crosshair = nullptr;
        AmmoHud ammoHud;
        try {
            crosshair = new Crosshair();
            crosshair->SetColor(glm::vec3(1.0f, 1.0f, 1.0f));
            crosshair->SetSize(0.015f);
            crosshair->SetVisible(true);

            std::cout << "Crosshair initialized" << std::endl;
        }
        catch (const std::exception& e) {
            std::cout << "Failed to initialize crosshair: " << e.what() << std::endl;
            delete crosshair;
            crosshair = nullptr;
        }

        /* ================= ЗБРОЯ ================= */
        Weapon* weapon = nullptr;
        try {
            weapon = new Weapon();
            weapon->Initialize();
            std::cout << "Weapon created" << std::endl;
        }
        catch (const std::exception& e) {
            std::cout << "Failed to create weapon: " << e.what() << std::endl;
            delete weapon;
            weapon = nullptr;
        }

        /* ================= ГОЛОВНИЙ ЦИКЛ ================= */
        std::cout << "\n=== GAME STARTED ===" << std::endl;
        std::cout << "Controls:" << std::endl;
        std::cout << "  WASD - Move" << std::endl;
        std::cout << "  Mouse - Look around" << std::endl;
        std::cout << "  Left Click - Shoot" << std::endl;
        std::cout << "  R - Reload" << std::endl;
        std::cout << "  ESC - Exit" << std::endl;
        std::cout << "========================\n" << std::endl;

        bool isRunning = true;
        int score = 0;
        float timeSinceLastShot = 0.0f;
        const float FIRE_RATE = 0.1f;
        const float playerRadius = 0.45f;

        // Встановлюємо проекцію один раз, оскільки розмір вікна не змінюється
        float aspectRatio = static_cast<float>(window.GetWidth()) / 
                           static_cast<float>(window.GetHeight());
        renderer.SetProjection(75.0f, aspectRatio, 0.01f, 500.0f);

        while (!window.ShouldClose() && isRunning) {
            // ================= ОНОВЛЕННЯ =================
            Time::Update();
            float deltaTime = Time::DeltaTime();

            Input::Update();
            window.PollEvents();

            // Вихід
            if (Input::IsKeyPressed(GLFW_KEY_ESCAPE)) {
                isRunning = false;
            }

            // Сцена
            scene.Update(deltaTime);

            {
                glm::vec3 playerPos = player.GetPosition();
                for (auto* treeEntity : scene.GetEntitiesOfType<Tree>()) {
                    glm::vec3 treePos = treeEntity->GetPosition();
                    glm::vec2 delta(playerPos.x - treePos.x, playerPos.z - treePos.z);
                    float dist = glm::length(delta);
                    float minDist = treeEntity->GetCollisionRadius() + playerRadius;
                    if (dist > 0.0f && dist < minDist) {
                        glm::vec2 pushDir = delta / dist;
                        playerPos.x = treePos.x + pushDir.x * minDist;
                        playerPos.z = treePos.z + pushDir.y * minDist;
                    }
                }
                {
                    glm::vec3 center = cottage.GetPosition() + glm::vec3(0.0f, cottageHalfSize.y, 0.0f);
                    glm::vec3 delta = playerPos - center;
                    glm::vec3 absDelta = glm::abs(delta);
                    glm::vec3 halfSize = cottageHalfSize + glm::vec3(playerRadius, 0.0f, playerRadius);
                    if (absDelta.x < halfSize.x && absDelta.z < halfSize.z) {
                        if (absDelta.x > absDelta.z) {
                            playerPos.x = center.x + (delta.x >= 0.0f ? halfSize.x : -halfSize.x);
                        }
                        else {
                            playerPos.z = center.z + (delta.z >= 0.0f ? halfSize.z : -halfSize.z);
                        }
                    }
                }
                player.SetPosition(playerPos);
            }

            for (auto it = bullets.begin(); it != bullets.end(); ) {
                if (!(*it)->IsAlive()) {
                    scene.RemoveEntity(*it);
                    it = bullets.erase(it);
                }
                else {
                    ++it;
                }
            }

            // Камера
            camera.Update(deltaTime);
            renderer.SetCamera(camera);

            // Зброя
            if (weapon) {
                weapon->UpdateWithCamera(camera, deltaTime);

                // Постріл
                timeSinceLastShot += deltaTime;
                if (Input::IsMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT) &&
                    timeSinceLastShot >= FIRE_RATE &&
                    weapon->GetCurrentAmmo() > 0 &&
                    !weapon->IsReloading()) {

                    if (weapon->Shoot()) {
                        timeSinceLastShot = 0.0f;

                        // Camera recoil
                        float yawKick = recoilYawDist(gen) * weapon->GetRecoilKickYaw();
                        camera.AddRecoil(weapon->GetRecoilKickPitch(), yawKick);

                        const float bulletSpeed = 60.0f;
                        glm::vec3 bulletOrigin = camera.GetPosition()
                            + camera.GetFront() * 0.6f
                            + camera.GetRight() * 0.2f
                            + camera.GetUp() * -0.15f;
                        glm::vec3 bulletVelocity = camera.GetFront() * bulletSpeed;
                        auto& bullet = scene.CreateEntity<Bullet>(bulletOrigin, bulletVelocity);
                        bullets.push_back(&bullet);

                        // Raycast для перевірки влучання
                        RaycastResult result = physicsWorld.Raycast(
                            camera.GetPosition(),
                            camera.GetFront(),
                            100.0f
                        );

                        if (result.hit && result.hitObject != nullptr) {
                            score += 10;

                            auto* entity = static_cast<Entity*>(result.hitObject);
                            if (entity) {
                                entity->OnHit(result);
                            }

                            std::cout << "Hit! Score: " << score << std::endl;
                        }
                        else {
                            std::cout << "Miss! Score: " << score << std::endl;
                        }
                    }
                }
            }

            // Перезарядка
            if (Input::IsKeyPressed(GLFW_KEY_R) &&
                !weapon->IsReloading() &&
                weapon->GetCurrentAmmo() < weapon->GetMagazineSize()) {
                weapon->Reload();
            }

            // Прицілювання
            weapon->Aim(Input::IsMouseButtonPressed(GLFW_MOUSE_BUTTON_RIGHT));

            // Фізика
            physicsWorld.Update(deltaTime);

            // ================= РЕНДЕРИНГ =================
            renderer.BeginFrame({ 0.0f, 0.0f, 0.0f, 1.0f });

            // 1️⃣ SKYBOX - ПЕРШИЙ
            if (skybox) {
                glm::mat4 projection = glm::perspective(
                    glm::radians(75.0f),
                    aspectRatio,
                    0.1f,
                    100.0f
                );
                skybox->Render(renderer, camera, projection);
            }

            // 2️⃣ СЦЕНА (земля, дерева)
            // Передаємо позицію камери для освітлення
            Shader* groundShader = AssetManager::GetShader("ground");
            if (groundShader) {
                groundShader->Use();
                groundShader->SetVec3("viewPos", camera.GetPosition());
            }

            // Ensure opaque geometry is rendered without blending so skybox doesn't show through
            GLboolean blendingWasEnabled = glIsEnabled(GL_BLEND);
            glDisable(GL_BLEND);

            for (auto* groundEntity : scene.GetEntitiesOfType<Ground>()) {
                groundEntity->Render(renderer);
            }

            for (auto* vegetationEntity : scene.GetEntitiesOfType<VegetationEntity>()) {
                vegetationEntity->Render(renderer);
            }

            if (blendingWasEnabled) {
                glEnable(GL_BLEND);
            }

            for (auto* treeEntity : scene.GetEntitiesOfType<Tree>()) {
                treeEntity->Render(renderer);
            }

            for (auto* cottageEntity : scene.GetEntitiesOfType<Cottage>()) {
                cottageEntity->Render(renderer);
            }

            for (auto* bulletEntity : scene.GetEntitiesOfType<Bullet>()) {
                bulletEntity->Render(renderer);
            }

            // 3️⃣ ЗБРОЯ (FPS вид) - weapon is typically opaque
            if (weapon) {
                weapon->Render(renderer);
            }

            // Restore blending state for UI (crosshair etc.)
            if (!blendingWasEnabled) {
                glDisable(GL_BLEND);
            }

            // 4️⃣ ПРИЦІЛ (UI)
            if (crosshair) {
                crosshair->Render(renderer);
            }

            if (weapon) {
                ammoHud.Render(renderer, weapon->GetCurrentAmmo(), weapon->GetMagazineSize());
            }

            renderer.EndFrame();
            window.SwapBuffers();
        }

        /* ================= ЗАВЕРШЕННЯ ================= */
        std::cout << "\n=== SHUTTING DOWN ===" << std::endl;
        std::cout << "Final score: " << score << std::endl;

        delete skybox;
        delete crosshair;
        delete weapon;

        AssetManager::Clear();
        std::cout << "Game finished" << std::endl;

        return 0;
    }
    catch (const std::exception& e) {
        std::cerr << "[FATAL ERROR] " << e.what() << std::endl;
        return -1;
    }
    catch (...) {
        std::cerr << "[UNKNOWN FATAL ERROR]" << std::endl;
        return -1;
    }
}