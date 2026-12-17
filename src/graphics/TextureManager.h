#pragma once
#include <string>
#include <unordered_map>
#include <SDL3/SDL.h>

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

        SDL_Texture* getTexture(const std::string& key);
        friend class GraphicsSystem;
    };
}