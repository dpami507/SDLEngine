#include "RenderContext.h"
#include "SDL3/SDL_init.h"

using namespace engine::debug;

namespace engine::graphics
{
    bool RenderContext::init(uint32_t width, uint32_t height) {

        mScreenWidth = width;
        mScreenHeight = height;

        //Initialize SDL Video
        if (!SDL_Init(SDL_INIT_VIDEO))
        {
            Debug::error() << "Could not initialize SDL3: " << SDL_GetError();
            return false;
        }
        //Create Window
        mWindow = SDL_CreateWindow("My SDL3 Window", width, height, SDL_WINDOW_RESIZABLE);
        if (mWindow == NULL) {
            // Window could not be made...
            Debug::error() << "Could not create window: " << SDL_GetError();
            return false;
        }
        //Create Renderer
        mRenderer = SDL_CreateRenderer(mWindow, nullptr);
        if (mRenderer == NULL) {
            // Window could not be made...
            Debug::error() << "Could not create renderer: " << SDL_GetError();
            return false;
        }
        Debug::log(DBG_BLUE, "[INIT]") << "Render Context Inititialized";
        return true;
    }
    void RenderContext::cleanup() {
        Debug::log(DBG_YELLOW, "[CLEANUP]") << "Cleaning up Render Context";

        SDL_DestroyWindow(mWindow);
        SDL_DestroyRenderer(mRenderer);
    }

    SDL_Renderer *RenderContext::getRenderer() {
        return mRenderer;
    }
    SDL_Window *RenderContext::getWindow() {
        return mWindow;
    }
}
