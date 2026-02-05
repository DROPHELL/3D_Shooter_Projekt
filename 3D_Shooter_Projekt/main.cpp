#include <iostream>
#include <memory>
#include <random>
#include <algorithm>
#include <cmath>
#include <sstream>
#include <iomanip>
#include <array>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "core/Window.h"
#include "core/Input.h"
#include "core/Time.h"
#include "core/camera.h"
#include "core/WeaponCamera.h"

#include "graphics/Renderer.h"
#include "graphics/skybox.h"
#include "graphics/Texture.h" 

#include "scene/Scene.h"

#include "entities/ground.h"
#include "entities/Bullet.h"
#include "entities/Cottage.h"
#include "entities/SpookyManor.h"
#include "entities/Player.h"
#include "entities/VegetationEntity.h"
#include "entities/Tree.h"
#include "entities/Weapon.h"
#include "entities/Enemy.h"
#include "entities/Entity.h"

#include "ui/Crosshair.h"
#include "ui/AmmoHud.h"

#include "loaders/AssetManager.h"
#include "physics/Physics.h"


int main() {
    try {
        std::cout << "=== 3D FPS Shooter ===" << std::endl;
        std::cout << "Initializing..." << std::endl;

       
        Window window(1280, 720, "3D Shooter");
        std::cout << "Window created" << std::endl;

        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
            throw std::runtime_error("Failed to init GLAD");
        std::cout << "GLAD initialized" << std::endl;

        glfwSwapInterval(1);
        glEnable(GL_MULTISAMPLE);

        
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        glEnable(GL_FRAMEBUFFER_SRGB);
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

        
        glfwSetInputMode(window.GetNativeWindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);

        
        Input::Init(window.GetNativeWindow());
        Renderer renderer;
        Scene scene;
        Physics physicsWorld;

        Camera camera({ 0.0f, 1.7f, 5.0f });
        WeaponCamera weaponCamera;
        camera.SetMovementSpeed(5.0f);
        camera.SetMouseSensitivity(0.1f);
        renderer.SetFogColor(glm::vec3(0.5f, 0.6f, 0.7f));
        renderer.SetFogRange(20.0f, 80.0f);
        renderer.SetFogDensity(0.03f);
        renderer.SetFogQuality(Renderer::FOG_HIGH);
        renderer.SetTonemapEnabled(true);
        renderer.SetTonemapExposure(1.0f);

        std::cout << "Core systems initialized" << std::endl;

     
        AssetManager::Init();
        std::cout << "Assets loaded" << std::endl;

             
        auto& ground = scene.CreateEntity<Ground>();
        ground.Initialize();


        ground.SetTextures(
            AssetManager::GetTexture("ground_blend") ? std::shared_ptr<Texture>(AssetManager::GetTexture("ground_blend"), [](Texture*){}) : std::shared_ptr<Texture>(),
            AssetManager::GetTexture("ground_dirt")  ? std::shared_ptr<Texture>(AssetManager::GetTexture("ground_dirt"),  [](Texture*){}) : std::shared_ptr<Texture>(),
            AssetManager::GetTexture("ground_grass") ? std::shared_ptr<Texture>(AssetManager::GetTexture("ground_grass"), [](Texture*){}) : std::shared_ptr<Texture>(),
            AssetManager::GetTexture("ground_path")  ? std::shared_ptr<Texture>(AssetManager::GetTexture("ground_path"),  [](Texture*){}) : std::shared_ptr<Texture>(),
            AssetManager::GetTexture("ground_mud")   ? std::shared_ptr<Texture>(AssetManager::GetTexture("ground_mud"),   [](Texture*){}) : std::shared_ptr<Texture>(),
            AssetManager::GetTexture("grass_flowers") ? std::shared_ptr<Texture>(AssetManager::GetTexture("grass_flowers"), [](Texture*){}) : std::shared_ptr<Texture>()
        );

        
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

        
        auto& player = scene.CreateEntity<Player>(camera);
        player.SetGround(&ground);
        player.SetPosition(glm::vec3(1.0f, 1.7f, 35.0f));
        (void)player;

        
        auto& cottage = scene.CreateEntity<Cottage>();
        cottage.Initialize();
        float cx = 70.0f;
        float cz = 91.0f;
        float cy = ground.GetHeightAt(cx, cz) + 1.5f;
        cottage.SetPosition(glm::vec3(cx, cy, cz));
        cottage.SetRotation(glm::vec3(0.0f, 180.0f, 0.0f));
        cottage.SetScale(glm::vec3(0.4f));
        glm::vec3 cottageHalfSize = cottage.GetHalfSize() * cottage.GetScale();
        physicsWorld.AddCollider(
            Collider::Box(cottage.GetPosition() + glm::vec3(0.0f, cottageHalfSize.y, 0.0f),
                cottageHalfSize),
            &cottage
        );

        
        auto& spookyManor = scene.CreateEntity<SpookyManor>();
        spookyManor.Initialize();

        spookyManor.SetScale(glm::vec3(1.8f));

        float manorX = 14.0f;
        float manorZ = 54.0f;
        float manorY = ground.GetHeightAt(manorX, manorZ) - 0.2f;
        spookyManor.SetPosition({ manorX, manorY, manorZ });
        spookyManor.SetRotation(glm::vec3(0.0f, 180.0f, 0.0f));

        physicsWorld.AddCollider(
            Collider::Box(
                spookyManor.GetPosition() + glm::vec3(-4.5f, 2.5f, 0.0f),
                glm::vec3(1.2f, 2.5f, 6.0f)
            ),
            &spookyManor
        );
        physicsWorld.AddCollider(
            Collider::Box(
                spookyManor.GetPosition() + glm::vec3(4.5f, 2.5f, 0.0f),
                glm::vec3(1.2f, 2.5f, 6.0f)
            ),
            &spookyManor
        );
        physicsWorld.AddCollider(
            Collider::Box(
                spookyManor.GetPosition() + glm::vec3(0.0f, 5.5f, 0.0f),
                glm::vec3(4.0f, 1.2f, 6.0f)
            ),
            &spookyManor
        );

        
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

            
            physicsWorld.AddCollider(
                Collider::Sphere(tree.GetPosition() + glm::vec3(0.0f, tree.GetCollisionHeight() * 0.5f, 0.0f),
                    tree.GetCollisionRadius()),
                &tree
            );
        }
        std::cout << "Trees created" << std::endl;

        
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

        const std::array<const char*, 2> enemyModels = {
            "Assets/Models/Killers/Character_Killer.obj",
            "Assets/Models/Killers/Character_Killer_01.obj"
        };
        const std::array<const char*, 2> enemyTextures = {
            "Assets/Textures/NPS/Character_Killer.png",
            "Assets/Textures/NPS/Character_Killer_01.png"
        };

        std::random_device enemyRd;
        std::mt19937 enemyGen(enemyRd());
        std::uniform_real_distribution<float> enemyPosDist(-120.0f, 120.0f);
        const int enemyCount = 12;
        const float enemyColliderRadius = 0.8f;

        for (int i = 0; i < enemyCount; ++i) {
            float x = 0.0f;
            float z = 0.0f;
            float groundY = 0.0f;
            bool placed = false;

            for (int attempt = 0; attempt < 40; ++attempt) {
                x = enemyPosDist(enemyGen);
                z = enemyPosDist(enemyGen);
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

            auto& enemy = scene.CreateEntity<Enemy>();
           enemy.SetGround(&ground);
            enemy.SetGroundOffset(0.0f);
            int variant = i % 2;
            enemy.SetModelPath(enemyModels[variant]);
            enemy.SetTexturePath(enemyTextures[variant]);
            enemy.SetPosition({ x, groundY, z });
            enemy.SetScale(glm::vec3(0.8f));
            enemy.SetTarget(&player);
            enemy.SetRadius(enemyColliderRadius);
            enemy.Initialize();

            glm::vec3 enemyScale = enemy.GetScale();
            physicsWorld.AddCollider(
                Collider::Box(
                    enemy.GetPosition() + glm::vec3(0.0f, 0.9f * enemyScale.y, 0.0f),
                    glm::vec3(0.35f, 0.9f, 0.25f) * enemyScale
                ),
                &enemy,
                true
            );
        }
     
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
        float fpsTimer = 0.0f;
        int fpsFrames = 0;
        float currentFPS = 0.0f;
        const std::string baseTitle = "3D Shooter";
        double statsTimer = 0.0;
        int frameCount = 0;

      
        float aspectRatio = static_cast<float>(window.GetWidth()) / 
                           static_cast<float>(window.GetHeight());
        const float worldFov = 70.0f;
        const float worldNear = 0.1f;
        const float worldFar = 1000.0f;
        renderer.SetProjection(worldFov, aspectRatio, worldNear, worldFar);

        while (!window.ShouldClose() && isRunning) {
            
            Time::Update();
            float deltaTime = Time::DeltaTime();

            Input::Update();
            window.PollEvents();

           
            if (Input::IsKeyPressed(GLFW_KEY_ESCAPE)) {
                isRunning = false;
            }

           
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
                {
                    auto resolveManorBox = [&](const glm::vec3& center, const glm::vec3& halfSize) {
                        glm::vec3 delta = playerPos - center;
                        glm::vec3 absDelta = glm::abs(delta);
                        glm::vec3 expanded = halfSize + glm::vec3(playerRadius, 0.0f, playerRadius);
                        if (absDelta.x < expanded.x && absDelta.z < expanded.z) {
                            if (absDelta.x > absDelta.z) {
                                playerPos.x = center.x + (delta.x >= 0.0f ? expanded.x : -expanded.x);
                            }
                            else {
                                playerPos.z = center.z + (delta.z >= 0.0f ? expanded.z : -expanded.z);
                            }
                        }
                    };

                    glm::vec3 manorBase = spookyManor.GetPosition();
                    resolveManorBox(manorBase + glm::vec3(-4.5f, 2.5f, 0.0f), glm::vec3(1.2f, 2.5f, 6.0f));
                    resolveManorBox(manorBase + glm::vec3(4.5f, 2.5f, 0.0f), glm::vec3(1.2f, 2.5f, 6.0f));
                    resolveManorBox(manorBase + glm::vec3(0.0f, 5.5f, 0.0f), glm::vec3(4.0f, 1.2f, 6.0f));
                }
                player.SetPosition(playerPos);
            }

            for (auto* enemyEntity : scene.GetEntitiesOfType<Enemy>()) {
                glm::vec3 enemyScale = enemyEntity->GetScale();
                physicsWorld.UpdateColliderCenter(
                    enemyEntity,
                    enemyEntity->GetPosition() + glm::vec3(0.0f, 0.9f * enemyScale.y, 0.0f)
                );
            }

            for (auto* bulletEntity : scene.GetEntitiesOfType<Bullet>()) {
                if (!bulletEntity->IsAlive()) {
                    continue;
                }

                for (auto* enemyEntity : scene.GetEntitiesOfType<Enemy>()) {
                    if (!enemyEntity->IsAlive()) {
                        continue;
                    }

                    float dist = glm::length(bulletEntity->GetPosition() - enemyEntity->GetPosition());
                    if (dist <= enemyColliderRadius) {
                        enemyEntity->TakeDamage(25);
                        if (!enemyEntity->IsAlive()) {
                            physicsWorld.RemoveCollider(enemyEntity);
                        }
                        bulletEntity->Kill();
                        break;
                    }
                }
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

           
            camera.Update(deltaTime);
            renderer.SetCamera(camera);

            weaponCamera.Update(window.GetWidth(), window.GetHeight());

            
            if (weapon) {
                weapon->UpdateWithCamera(camera, deltaTime);

                
                timeSinceLastShot += deltaTime;
                if (Input::IsMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT) &&
                    timeSinceLastShot >= FIRE_RATE &&
                    weapon->GetCurrentAmmo() > 0 &&
                    !weapon->IsReloading()) {

                    if (weapon->Shoot()) {
                        timeSinceLastShot = 0.0f;
                        std::cout << "SHOT FIRED" << std::endl;

                        
                        float yawKick = recoilYawDist(gen) * weapon->GetRecoilKickYaw();
                        camera.AddRecoil(weapon->GetRecoilKickPitch(), yawKick);

                        const float bulletSpeed = 60.0f;
                        glm::vec3 muzzleOffset = glm::vec3(weapon->GetFPSAttachmentMatrix()[3]);
                        glm::vec3 bulletOrigin = camera.GetPosition()
                            + camera.GetRight() * muzzleOffset.x
                            + camera.GetUp() * muzzleOffset.y
                            + camera.GetFront() * muzzleOffset.z;
                        glm::vec3 bulletVelocity = camera.GetFront() * bulletSpeed;
                        auto& bullet = scene.CreateEntity<Bullet>(bulletOrigin, bulletVelocity);
                        bullets.push_back(&bullet);

                        
                        glm::vec3 rayOrigin = camera.GetPosition();
                        glm::vec3 rayDir = glm::normalize(camera.GetFront());
                        RaycastEnemyResult hitResult = scene.RaycastEnemy(rayOrigin, rayDir);
                        if (hitResult.enemy) {
                            std::cout << "ENEMY HIT!" << std::endl;
                            hitResult.enemy->takeDamage(hitResult.headshot ? 100 : 25);
                            std::cout << hitResult.enemy->GetHealth() << "\n";
                            if (!hitResult.enemy->IsAlive()) {
                                physicsWorld.RemoveCollider(hitResult.enemy);
                            }
                        }
                        else {
                            RaycastResult result = physicsWorld.Raycast(
                                rayOrigin,
                                rayDir,
                                100.0f
                            );

                            if (result.hit) {
                                std::cout << "Ray hit object ptr=" << result.hitObject << std::endl;
                            } else {
                                std::cout << "Ray missed" << std::endl;
                            }

                            if (result.hit && result.hitObject != nullptr) {
                                score += 10;

                                auto* entity = static_cast<Entity*>(result.hitObject);
                                if (entity) {
                                    entity->OnHit(result);

                                    auto* enemy = dynamic_cast<Enemy*>(entity);
                                    if (enemy && !enemy->IsAlive()) {
                                        physicsWorld.RemoveCollider(enemy);
                                    }
                                }

                                std::cout << "Hit! Score: " << score << std::endl;
                            }
                            else {
                                std::cout << "Miss! Score: " << score << std::endl;
                            }
                        }
                    }
                }
            }

            
            if (Input::IsKeyPressed(GLFW_KEY_R) &&
                !weapon->IsReloading() &&
                weapon->GetCurrentAmmo() < weapon->GetMagazineSize()) {
                weapon->Reload();
            }

            
            weapon->Aim(Input::IsMouseButtonPressed(GLFW_MOUSE_BUTTON_RIGHT));

            
            physicsWorld.Update(deltaTime);
            for (auto* enemyEntity : scene.GetEntitiesOfType<Enemy>()) {
                physicsWorld.UpdateColliderCenter(
                    enemyEntity,
                    enemyEntity->GetPosition()
                );
            }

            fpsTimer += deltaTime;
            fpsFrames++;
            if (fpsTimer >= 1.0f) {
                currentFPS = static_cast<float>(fpsFrames) / fpsTimer;
                fpsFrames = 0;
                fpsTimer = 0.0f;

                if (currentFPS < 30.0f) {
                    renderer.SetFogQuality(Renderer::FOG_LOW);
                    renderer.SetFogRange(50.0f, 80.0f);
                }
                else if (currentFPS < 60.0f) {
                    renderer.SetFogQuality(Renderer::FOG_MEDIUM);
                    renderer.SetFogRange(20.0f, 80.0f);
                }
                else {
                    renderer.SetFogQuality(Renderer::FOG_HIGH);
                    renderer.SetFogRange(20.0f, 150.0f);
                }
            }

           
            renderer.BeginFrame({ 0.0f, 0.0f, 0.0f, 1.0f });

            glEnable(GL_DEPTH_TEST);
            glDepthMask(GL_TRUE);

           
            if (skybox) {
                glm::mat4 projection = glm::perspective(
                    glm::radians(75.0f),
                    aspectRatio,
                    0.1f,
                    100.0f
                );
                skybox->Render(renderer, camera, projection);
            }

            Shader* groundShader = AssetManager::GetShader("ground");
            if (groundShader) {
                groundShader->Use();
                groundShader->SetVec3("viewPos", camera.GetPosition());
            }

            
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

            for (auto* manorEntity : scene.GetEntitiesOfType<SpookyManor>()) {
                manorEntity->Render(renderer);
            }

            for (auto* enemyEntity : scene.GetEntitiesOfType<Enemy>()) {
                enemyEntity->Render(renderer);
            }

            for (auto* bulletEntity : scene.GetEntitiesOfType<Bullet>()) {
                bulletEntity->Render(renderer);
            }

           
            if (weapon) {
                glClear(GL_DEPTH_BUFFER_BIT);
                glDisable(GL_DEPTH_TEST);
                glDepthMask(GL_FALSE);

                renderer.SetViewMatrix(glm::mat4(1.0f));
                renderer.SetProjection(weaponCamera.GetProjection());
                weapon->Render(renderer);

                renderer.SetCamera(camera);
                renderer.SetProjection(worldFov, aspectRatio, worldNear, worldFar);

                glDepthMask(GL_TRUE);
                glEnable(GL_DEPTH_TEST);
            }

           
            if (!blendingWasEnabled) {
                glDisable(GL_BLEND);
            }

           
            if (crosshair) {
                crosshair->Render(renderer);
            }

            {
                glm::vec3 playerPos = player.GetPosition();
                float groundY = ground.GetHeightAt(playerPos.x, playerPos.z);
                ammoHud.RenderPosition(
                    renderer,
                    static_cast<int>(std::round(playerPos.x)),
                    static_cast<int>(std::round(groundY)),
                    static_cast<int>(std::round(playerPos.z))
                );
            }

            if (weapon) {
                ammoHud.Render(renderer, weapon->GetCurrentAmmo(), weapon->GetTotalAmmo());
            }


            renderer.EndFrame();

            statsTimer += deltaTime;
            frameCount += 1;
            if (statsTimer >= 1.0) {
                const double fps = static_cast<double>(frameCount) / statsTimer;
                const auto& stats = renderer.GetStats();
                const auto& timing = renderer.GetFrameTiming();
                std::ostringstream title;
                title << baseTitle << " | FPS: " << std::fixed << std::setprecision(1) << fps
                      << " | CPU: " << std::setprecision(2) << timing.cpuMs << " ms"
                      << " | GPU: " << std::setprecision(2) << timing.gpuMs << " ms"
                      << " | Draws: " << stats.drawCalls
                      << " | Tris: " << stats.triangleCount
                      << " | Shader switches: " << stats.shaderSwitches;
                window.SetTitle(title.str());
                statsTimer = 0.0;
                frameCount = 0;
            }

            window.SwapBuffers();
        }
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