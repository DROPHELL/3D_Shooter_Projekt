#pragma once
#include <string>
#include <iostream>
#include <ctime>
#include "Entity.h"
#include "graphics/shader.h"
#include "graphics/Texture.h"
#include <memory>
#include <vector>


class Renderer;

class Ground : public Entity {
public:
    Ground();
    ~Ground();


    void Initialize(); 
    void Update(float deltaTime) override;

    
    void Render(Renderer& renderer) override;

    
    void SetTextures(std::shared_ptr<Texture> blend,
        std::shared_ptr<Texture> dirt,
        std::shared_ptr<Texture> grass,
        std::shared_ptr<Texture> path,
        std::shared_ptr<Texture> mud,
        std::shared_ptr<Texture> grassFlowers);

    void SetTextureScale(float scale) { textureScale = scale; }
    void SetUseMultipleTextures(bool use) { useMultipleTextures = use; }

    float GetHeightAt(float worldX, float worldZ) const;
    bool IsRoadAt(float worldX, float worldZ, float threshold = 0.35f) const;

private:
    unsigned int vao = 0;
    unsigned int vbo = 0;
    unsigned int ebo = 0;
    unsigned int indicesCount = 0;

    
    std::shared_ptr<Texture> blendMap;
    std::shared_ptr<Texture> dirtTex;
    std::shared_ptr<Texture> grassTex;
    std::shared_ptr<Texture> grassFlowersTex;
    std::shared_ptr<Texture> pathTex;
    std::shared_ptr<Texture> mudTex;

   
    float textureScale = 50.0f;
    bool useMultipleTextures = true;

    
    void GenerateGrid(float size, int subdivisions);
    void LoadBlendMapData(const std::string& path);

    float groundSize = 100.0f;
    int groundSubdivisions = 100;
    std::vector<unsigned char> blendData;
    int blendWidth = 0;
    int blendHeight = 0;
    int blendChannels = 0;
};