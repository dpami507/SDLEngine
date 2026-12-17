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

	void GraphicsSystem::drawSprite(const Sprite& sprite, const math::Vector2& position, float angle) {

		SDL_FRect rect;
		SDL_FPoint rectCenter;

		SDL_Texture* texture = mTextureManager->getTexture(sprite.getTextureKey());

		rect = { position.x, position.y, (float)sprite.width(),(float)sprite.height()};
		rectCenter = { (float)sprite.width() / 2, (float)sprite.height() / 2 };

		// Draw
		SDL_SetTextureColorMod(texture, sprite.getColor().getRed(), sprite.getColor().getGreen(), sprite.getColor().getBlue());
		SDL_RenderTextureRotated(mRenderContext->getRenderer(), texture, NULL, &rect, angle, &rectCenter, SDL_FLIP_NONE);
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