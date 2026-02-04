#pragma once
#include <string>
#include <iostream>
#include <ctime>
#include <unordered_map>
#include <memory>
#include <vector>

class Shader;
class Texture;

class AssetManager {
public:
    AssetManager() = delete;
    AssetManager(const AssetManager&) = delete;
    AssetManager& operator=(const AssetManager&) = delete;

    // Ініціалізація та очищення
    static void Init();
    static void Clear();

    // Перевірка готовності
    static bool IsInitialized() { return initialized; }

    // Шейдери
    static Shader* GetShader(const std::string& name);
    static bool HasShader(const std::string& name);
    static void LoadShader(
        const std::string& name,
        const std::string& vertexPath,
        const std::string& fragmentPath
    );

    // Текстури
    static Texture* GetTexture(const std::string& name);
    static bool HasTexture(const std::string& name);
    static void LoadTexture(
        const std::string& name,
        const std::string& path,
        bool flipUV = true,
        bool mipmaps = true
    );

    // Статистика
    struct Statistics {
        size_t shaderCount = 0;
        size_t textureCount = 0;
        size_t modelCount = 0;
        size_t totalMemoryUsage = 0; // в байтах (приблизно)
    };

    static Statistics GetStats();

    // Hot reload (для розробки)
    static void SetHotReloadEnabled(bool enabled);
    static void Update();
    static void CheckForChanges();

    // Debug
    static void PrintLoadedAssets();

private:
    static bool initialized;
    static bool hotReloadEnabled;

    static std::unordered_map<std::string, std::unique_ptr<Shader>> shaders;
    static std::unordered_map<std::string, std::unique_ptr<Texture>> textures;

    // Для hot reload
    struct FileWatcher {
        std::string filePath;
        std::time_t lastModified;
    };
    static std::vector<FileWatcher> watchedFiles;

    static void WatchFile(const std::string& filePath);
    static std::time_t GetFileModificationTime(const std::string& path);
};