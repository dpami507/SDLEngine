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
	bool GraphicsSystem::init(RenderContext* renderContext, TextureManager* textureManager)
	{
		mRenderContext = renderContext;
		mTextureManager = textureManager;
		Debug::log(DBG_BLUE, "[INIT]") << "Graphics System Inititialized";
		return true;
	}
	//Cleanup renderer and window
	void GraphicsSystem::cleanup()
	{
		Debug::log(DBG_YELLOW, "[CLEANUP]") << "Cleaning up Graphics System";
	}
	void GraphicsSystem::draw(Quad quad, const math::Vector2& position, const math::Vector2& scale, float angle) {
		SDL_Texture* texture = mTextureManager->getTexture(quad.textureID);
		quad.destRect.x = position.x; quad.destRect.y = position.y; // pos
		quad.destRect.w *= scale.x; quad.destRect.h *= scale.y; // scale

		SDL_FRect srcRect = toSDLRect(quad.srcRect);
		SDL_FRect destRect = toSDLRect(quad.destRect);

		SDL_FPoint rectCenter;
		rectCenter = { (float)quad.destRect.w / 2, (float)quad.destRect.h / 2 };

		SDL_SetTextureAlphaMod(texture, quad.color.getAlpha());
		SDL_SetTextureColorMod(texture, quad.color.getRed(), quad.color.getGreen(), quad.color.getBlue());

		SDL_RenderTextureRotated(mRenderContext->getRenderer(), texture, &srcRect, &destRect, angle, &rectCenter, SDL_FLIP_NONE);
	}

	SDL_FRect GraphicsSystem::toSDLRect(Rect rect) {
		return SDL_FRect{ rect.x, rect.y, rect.w, rect.h };
	}

	/*
	*Clear the renderer to a color
	@param Color to set screen to
	*/
	void GraphicsSystem::clearToColor(const engine::color::Color& color)
	{
		//Set color to draw
		SDL_SetRenderDrawColor(mRenderContext->getRenderer(), color.getRed(), color.getBlue(), color.getGreen(), color.getAlpha());
		//Clear the renderer with the color we just set
		SDL_RenderClear(mRenderContext->getRenderer());
	}
	//Flips the graphics system
	void GraphicsSystem::flip()
	{
		//Esetially a flip() function, takes the renderer and draws it
		SDL_RenderPresent(mRenderContext->getRenderer());
	}
}