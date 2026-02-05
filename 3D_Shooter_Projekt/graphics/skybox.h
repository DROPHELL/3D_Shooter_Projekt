#pragma once
#include <vector>
#include <string>
#include <memory>
#include <glm/glm.hpp>

class Shader;
class Renderer;
class Camera;

class Skybox {
public:
    Skybox();
    explicit Skybox(const std::vector<std::string>& faces);
    ~Skybox();


    void Initialize();
    void Initialize(const std::vector<std::string>& faces);


    bool IsInitialized() const { return initialized; }
    unsigned int GetCubemapID() const { return cubemap; }


    void Render(const Camera& camera, float aspectRatio = 16.0f / 9.0f);
    void Render(Renderer& renderer, const Camera& camera, const glm::mat4& projection);


    static std::vector<std::string> GetDefaultFaces();

private:
    unsigned int vao = 0;
    unsigned int vbo = 0;
    unsigned int cubemap = 0;
    bool initialized = false;


    unsigned int LoadCubemap(const std::vector<std::string>& faces);
    void CreateCube();
    void RenderInternal(Shader* shader, const glm::mat4& view, const glm::mat4& projection, Renderer* renderer);
};