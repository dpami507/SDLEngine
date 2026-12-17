#include "GraphicsSystem.h"

using namespace engine::debug;

namespace engine::graphics
{
	GraphicsSystem::~GraphicsSystem()
	{
		cleanup();
	}

	/*
	Initialize the Graphics System and SDL3
	@return returns true if initialized
	*/
	bool GraphicsSystem::init(const uint32_t width, const uint32_t height)
	{
		mScreenWidth = width;
		mScreenHeight = height;

		//Initialize SDL Video
		if (!SDL_Init(SDL_INIT_VIDEO))
		{
			Debug::error() << "Could not initialize SDL3: " << SDL_GetError();
			return false;
		}
		//Create Window
		mWindow = SDL_CreateWindow("My SDL3 Window", mScreenWidth, mScreenHeight, SDL_WINDOW_RESIZABLE);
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

		Debug::log(DBG_BLUE, "[INIT]") << "Graphics System Inititialized";

		return true;
	}
	//Cleanup renderer and window
	void GraphicsSystem::cleanup()
	{
		Debug::log(DBG_YELLOW, "[CLEANUP]") << "Cleaning up Graphics System";

		//Destroy window and renderer
		SDL_DestroyRenderer(mRenderer);
		SDL_DestroyWindow(mWindow);
	}

	void GraphicsSystem::drawSprite(Sprite& sprite, const engine::math::Vector2& position, float angle) {

		SDL_FRect rect;
		SDL_FPoint rectCenter;

		rect = { position.x, position.y, (float)sprite.width(),(float)sprite.height()};
		rectCenter = { (float)sprite.width() / 2, (float)sprite.height() / 2 };

		if (sprite.mTexture == nullptr)
			sprite.mTexture = SDL_CreateTextureFromSurface(mRenderer, sprite.mSurface);
		if (sprite.mTexture == nullptr)
			return;

		// Draw
		SDL_SetTextureColorMod(sprite.mTexture, sprite.mColor.getRed(), sprite.mColor.getGreen(), sprite.mColor.getBlue());
		SDL_RenderTextureRotated(mRenderer, sprite.mTexture, NULL, &rect, angle, &rectCenter, SDL_FLIP_NONE);
	}

	/*
	*Clear the renderer to a color
	@param Color to set screen to
	*/
	void GraphicsSystem::clearToColor(const engine::color::Color& color)
	{
		//Set color to draw
		SDL_SetRenderDrawColor(mRenderer, color.getRed(), color.getBlue(), color.getGreen(), color.getAlpha());
		//Clear the renderer with the color we just set
		SDL_RenderClear(mRenderer);
	}
	//Flips the graphics system
	void GraphicsSystem::flip()
	{
		//Esetially a flip() function, takes the renderer and draws it
		SDL_RenderPresent(mRenderer);
	}
}