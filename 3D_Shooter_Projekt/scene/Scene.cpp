#include "Scene.h"
#include "entities/Entity.h"
#include "graphics/Renderer.h"
#include <iostream>

void Scene::Update(float dt) {
    for (auto& entity : entities) {
        entity->Update(dt);
    }
}

// ВАЖЛИВО: УДАЛИТИ старий метод Render(Shader&)!
// void Scene::Render(Shader& shader) {
//     for (auto& entity : entities) {
//         entity->Render(shader); // Це НЕ працюватиме!
//     }
// }

// ЗАЛИШИТИ тільки цей метод:
void Scene::Render(Renderer& renderer) {
    // Всі сутності мають підтримувати Render(Renderer&)
    for (auto& entity : entities) {
        entity->Render(renderer);
    }
}