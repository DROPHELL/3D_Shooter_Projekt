#pragma once
#include <string>
#include <glm/glm.hpp>

class ModelLoader {
public:
    ModelLoader() = delete;
    ModelLoader(const ModelLoader&) = delete;
    ModelLoader& operator=(const ModelLoader&) = delete;

    
    static void LoadOBJ(
        const std::string& path,
        unsigned int& outVAO,
        unsigned int& outVBO,
        int& outVertexCount
    );

    static void LoadOBJWithBounds(
        const std::string& path,
        unsigned int& outVAO,
        unsigned int& outVBO,
        int& outVertexCount,
        glm::vec3& outMinBounds,
        glm::vec3& outMaxBounds
    );
};