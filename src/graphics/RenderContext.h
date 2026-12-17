#pragma once
#include "SDL3/SDL_render.h"
#include "Tracked.h"
#include "Debug.h"

namespace engine::graphics
{
    class RenderContext : public memory::Tracked
    {
    public:
        RenderContext() = default;
        ~RenderContext() = default;

        bool init(uint32_t width, uint32_t height);
        void cleanup();

        inline uint32_t getScreenWidth() const { return mScreenWidth; };
        inline uint32_t getScreenHeight() const { return mScreenHeight; };


        SDL_Renderer* getRenderer();
    private:
        SDL_Window* mWindow;
        SDL_Renderer* mRenderer;

        uint32_t mScreenWidth;
        uint32_t mScreenHeight;

        friend class GraphicsSystem;
        friend class TextureManager;

        SDL_Window* getWindow();
    };
}
