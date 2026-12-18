#include "TextureManager.h"

namespace engine::graphics {
    bool TextureManager::init(RenderContext* renderContext) {
        mRenderContext = renderContext;
        return true;
    }

    bool TextureManager::hasKey(const std::string &key) {
        auto it = mSurfTex.find(key);
        if (it != mSurfTex.end()) {
            return true;
        }
        return false;
    }

    void TextureManager::registerTexture(const std::string& key, const std::string& filepath) {
        if (hasKey(key)) {
            debug::Debug::error() << "Texture key: " << key << "already registered";
            return;
        }

        SDL_Surface* surface = SDL_LoadPNG(filepath.c_str());
        SDL_Texture* texture = SDL_CreateTextureFromSurface(mRenderContext->getRenderer(), surface);
        SDL_DestroySurface(surface);

        mSurfTex.insert({key, texture});
    }
    void TextureManager::registerTexture(const std::string &key, SDL_Texture *texture) {
        if (hasKey(key)) {
            debug::Debug::error() << "Texture key: " << key << "already registered";
            return;
        }
        mSurfTex.insert({key, texture});
    }

    SDL_Texture* TextureManager::getTexture(const std::string& key) {
        auto it = mSurfTex.find(key);
        if (it != mSurfTex.end()) {
            return it->second;
        }
        return nullptr;
    }
}
