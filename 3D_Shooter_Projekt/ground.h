#pragma once
#include "Entity.h"
#include "../graphics/shader.h"
#include "../graphics/Texture.h"
#include <vector>

class Ground : public Entity
{
public:
    Ground(float size = 100.0f, int resolution = 50);
    ~Ground();

    void Update(float deltaTime) override;
    void Render() override;

    // Texture loading
    bool LoadGrassTexture(const std::string& path);
    bool LoadGrassVariation(const std::string& path);
    bool LoadDirtTexture(const std::string& path);
    bool LoadPathTexture(const std::string& path);
    bool LoadBlendMap(const std::string& path);

    // Settings
    void SetGrassScale(float scale);
    void SetPathScale(float scale);
    void SetBlendStrength(float strength);
    void SetTestMode(bool enabled);

    // Getters
    unsigned int GetGrassTexture() const { return m_grassTexture.GetID(); }
    unsigned int GetGrassVariation() const { return m_grassVariation.GetID(); }
    unsigned int GetDirtTexture() const { return m_dirtTexture.GetID(); }
    unsigned int GetPathTexture() const { return m_pathTexture.GetID(); }
    unsigned int GetBlendMap() const { return m_blendMap.GetID(); }

    float GetSize() const { return m_size; }
    float GetHeightAt(float x, float z) const;

    // Create default blend map if loading fails
    void CreateDefaultBlendMap();

    // Bounding box
    BoundingBox GetBoundingBox() const override;

    // Shader
    void SetShader(Shader* shader) { m_shader = shader; }

private:
    void generateTerrain();
    void setupBuffers();
    void generateBlendMap(int width, int height);

    float m_size;
    int m_resolution;
    int m_vertexCount;

    unsigned int m_VAO;
    unsigned int m_VBO;
    unsigned int m_EBO;

    Texture m_grassTexture;
    Texture m_grassVariation;
    Texture m_dirtTexture;
    Texture m_pathTexture;
    Texture m_blendMap;

    Shader* m_shader;

    // Terrain settings
    float m_grassScale;
    float m_pathScale;
    float m_blendStrength;
    bool m_testMode;

    // Height data for collision
    std::vector<float> m_heightData;
};