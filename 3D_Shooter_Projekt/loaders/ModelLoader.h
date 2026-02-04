#pragma once
#include <string>

class ModelLoader {
public:
    ModelLoader() = delete;
    ModelLoader(const ModelLoader&) = delete;
    ModelLoader& operator=(const ModelLoader&) = delete;

    // Loads OBJ with triangulated faces (v/vt/vn)
    static void LoadOBJ(
        const std::string& path,
        unsigned int& outVAO,
        unsigned int& outVBO,
        int& outVertexCount
    );
};