#pragma once
#include <glm/glm.hpp>
#include <memory>

class Camera;
class Shader;

class Renderer {
public:
    Renderer();
    ~Renderer();

    // Основний цикл рендерингу
    void BeginFrame(const glm::vec4& clearColor = glm::vec4(0.1f, 0.1f, 0.15f, 1.0f));
    void EndFrame();

    // Налаштування камери
    void SetCamera(const Camera& camera);
    void SetProjection(float fov, float aspectRatio, float nearPlane, float farPlane);

    // Отримання матриць
    const glm::mat4& GetView() const { return view; }
    const glm::mat4& GetProjection() const { return projection; }
    glm::mat4 GetViewProjection() const { return projection * view; }
    const glm::vec3& GetCameraPosition() const { return cameraPosition; }

    // Статистика
    void ResetStats();
    struct Statistics {
        uint32_t drawCalls = 0;
        uint32_t triangleCount = 0;
        uint32_t vertexCount = 0;
    };
    const Statistics& GetStats() const { return stats; }

    // Утиліти
    void SetViewport(int x, int y, int width, int height);
    void EnableDepthTest(bool enable = true);
    void EnableBlending(bool enable = true);
    void EnableCulling(bool enable = true, bool cullBack = true);

private:
    glm::mat4 view;
    glm::mat4 projection;
    glm::vec3 cameraPosition{ 0.0f };
    Statistics stats;

    // Стан OpenGL
    bool depthTestEnabled = true;
    bool blendingEnabled = true;
    bool cullingEnabled = true;
};