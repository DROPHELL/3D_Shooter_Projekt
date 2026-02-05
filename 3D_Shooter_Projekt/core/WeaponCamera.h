#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class WeaponCamera {
public:
    void Update(int width, int height) {
        float aspect = static_cast<float>(width) / static_cast<float>(height);
        projection = glm::perspective(
            glm::radians(70.0f),
            aspect,
            0.01f,
            10.0f
        );
    }

    const glm::mat4& GetProjection() const {
        return projection;
    }

private:
    glm::mat4 projection{ 1.0f };
};
