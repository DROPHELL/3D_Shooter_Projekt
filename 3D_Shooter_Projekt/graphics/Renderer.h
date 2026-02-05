#pragma once
#include <glm/glm.hpp>
#include <cstdint>
#include <memory>
#include <chrono>

class Camera;
class Shader;

class Renderer {
public:
    Renderer();
    ~Renderer();

  
    void BeginFrame(const glm::vec4& clearColor = glm::vec4(0.1f, 0.1f, 0.15f, 1.0f));
    void EndFrame();

   
    void SetCamera(const Camera& camera);
    void SetProjection(float fov, float aspectRatio, float nearPlane, float farPlane);
    void SetProjection(const glm::mat4& projectionMatrix) { projection = projectionMatrix; }
    void SetViewMatrix(const glm::mat4& viewMatrix) { view = viewMatrix; }

    
    const glm::mat4& GetView() const { return view; }
    const glm::mat4& GetProjection() const { return projection; }
    glm::mat4 GetViewProjection() const { return projection * view; }
    const glm::vec3& GetCameraPosition() const { return cameraPosition; }

    
    void ResetStats();
    struct Statistics {
        uint32_t drawCalls = 0;
        uint32_t triangleCount = 0;
        uint32_t vertexCount = 0;
        uint32_t shaderSwitches = 0;
    };
    const Statistics& GetStats() const { return stats; }

    struct FrameTiming {
        double cpuMs = 0.0;
        double gpuMs = 0.0;
    };
    const FrameTiming& GetFrameTiming() const { return frameTiming; }

    void RegisterDrawCall(uint32_t vertices, uint32_t triangles, uint32_t instances = 1);

   
    void SetViewport(int x, int y, int width, int height);
    void EnableDepthTest(bool enable = true);
    void EnableBlending(bool enable = true);
    void EnableCulling(bool enable = true, bool cullBack = true);

    enum FogQuality {
        FOG_OFF = 0,
        FOG_LOW = 1,
        FOG_MEDIUM = 2,
        FOG_HIGH = 3
    };

    struct FogSettings {
        glm::vec3 color{ 0.5f, 0.6f, 0.7f };
        float start = 20.0f;
        float end = 80.0f;
        float density = 0.03f;
        FogQuality quality = FOG_HIGH;
    };

    const FogSettings& GetFog() const { return fog; }
    void SetFogColor(const glm::vec3& color) { fog.color = color; }
    void SetFogRange(float start, float end) { fog.start = start; fog.end = end; }
    void SetFogDensity(float density) { fog.density = density; }
    void SetFogQuality(FogQuality quality) { fog.quality = quality; }
    void ApplyFog(Shader& shader) const;

    struct TonemapSettings {
        bool enabled = true;
        float exposure = 1.0f;
    };

    void SetTonemapEnabled(bool enabled) { tonemap.enabled = enabled; }
    void SetTonemapExposure(float exposure) { tonemap.exposure = exposure; }
    void ApplyTonemap(Shader& shader) const;

private:
    glm::mat4 view;
    glm::mat4 projection;
    glm::vec3 cameraPosition{ 0.0f };
    Statistics stats;
    FrameTiming frameTiming;

    unsigned int gpuQueryStart = 0;
    unsigned int gpuQueryEnd = 0;
    std::chrono::high_resolution_clock::time_point frameStart;

    // Стан OpenGL
    bool depthTestEnabled = true;
    bool blendingEnabled = true;
    bool cullingEnabled = true;

    FogSettings fog;
    TonemapSettings tonemap;
};