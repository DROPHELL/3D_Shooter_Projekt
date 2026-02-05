#pragma once
#include <string>
#include <iostream>
#include <ctime>
#include "Entity.h"
#include <memory>
#include <glm/glm.hpp>


class Shader;
class Texture;
class Renderer;

class Tree : public Entity {
public:
    Tree();
    Tree(const std::string& modelPath, const std::string& texturePath);
    ~Tree();

    void Initialize();
    void Update(float deltaTime) override;

   
    void Render(Renderer& renderer) override;

    float GetCollisionRadius() const { return collisionRadius; }
    float GetCollisionHeight() const { return collisionHeight; }
    void SetCollisionRadius(float radius) { collisionRadius = radius; }
    void SetCollisionHeight(float height) { collisionHeight = height; }

    void SetModelPath(const std::string& path) { modelPath = path; }
    void SetTexturePath(const std::string& path) { texturePath = path; }
    glm::vec3 GetCollisionPosition() const {
        return GetPosition() + glm::vec3(0.0f, collisionHeight * 0.5f, 0.0f);
    }

private:
    
    unsigned int vao = 0;
    unsigned int vbo = 0;
    int vertexCount = 0;  

 
    std::shared_ptr<Texture> texture;

    std::string modelPath = "Assets/Models/Trees/tree5/pinet1.obj";
    std::string texturePath = "Assets/Models/Trees/tree5/pinet1.png";

    struct MeshCache {
        unsigned int vao = 0;
        unsigned int vbo = 0;
        int vertexCount = 0;
        int refCount = 0;
    };

    static std::unordered_map<std::string, MeshCache> meshCache;
    static unsigned int lowLodVao;
    static unsigned int lowLodVbo;
    static int lowLodVertexCount;
    static int lowLodRefCount;

  
    float collisionRadius = 1.0f;
    float collisionHeight = 5.0f;
};