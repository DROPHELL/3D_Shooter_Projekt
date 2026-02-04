#pragma once
#include <string>
#include <iostream>
#include <ctime>
#include <vector>
#include <memory>
#include <utility>
#include <type_traits>
#include <algorithm>

// Forward declarations
class Entity;
class Renderer;
class Shader;

class Scene {
public:
    Scene() = default;
    ~Scene() = default;

    void Update(float dt);

    // УДАЛИТИ: void Render(Shader& shader); // СТАРИЙ метод!
    void Render(Renderer& renderer); // НОВИЙ метод!

    // Створення сутності
    template<typename T, typename... Args>
    T& CreateEntity(Args&&... args) {
        static_assert(std::is_base_of_v<Entity, T>,
            "T must derive from Entity");

        auto entity = std::make_unique<T>(std::forward<Args>(args)...);
        T& ref = *entity;
        entities.push_back(std::move(entity));
        return ref;
    }

    // Видалення сутності
    template<typename T>
    void RemoveEntity(T* entity) {
        auto it = std::find_if(entities.begin(), entities.end(),
            [entity](const std::unique_ptr<Entity>& e) {
                return e.get() == entity;
            });

        if (it != entities.end()) {
            entities.erase(it);
        }
    }

    // Отримання сутностей за типом
    template<typename T>
    std::vector<T*> GetEntitiesOfType() {
        std::vector<T*> result;
        for (auto& entity : entities) {
            if (auto casted = dynamic_cast<T*>(entity.get())) {
                result.push_back(casted);
            }
        }
        return result;
    }

    // Очищення сцени
    void Clear() {
        entities.clear();
    }

    // Кількість сутностей
    size_t GetEntityCount() const { return entities.size(); }

private:
    std::vector<std::unique_ptr<Entity>> entities;
};