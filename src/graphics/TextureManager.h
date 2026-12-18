#pragma once
#include <string>
#include <unordered_map>

#include "GraphicsSystem.h"

namespace engine::graphics
{
    class TextureManager
    {
    public:
        TextureManager() = default;
        ~TextureManager() = default;

        bool init(RenderContext* renderContext);

        void registerTexture(const std::string& key, const std::string& filepath);
    private:
        RenderContext* mRenderContext = nullptr;
        std::unordered_map<std::string, SDL_Texture*> mSurfTex;
        bool hasKey(const std::string& key);

        SDL_Texture* getTexture(const std::string& key);
        void registerTexture(const std::string& key, SDL_Texture* texture);
        friend class GraphicsSystem;
    };
}