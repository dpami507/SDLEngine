#include "Text.h"

namespace engine::ui 
{
	Text::Text(const std::string& text, Font* font, float x, float y, float scaleX, float scaleY)
		: mText(text), mFont(font), mX(x), mY(y), mScaleX(scaleX), mScaleY(scaleY)
	{
	}
	void Text::draw(SDL_Renderer* renderer)
	{
		SDL_Color color(255, 255, 255, 255);
		SDL_Surface* surface = TTF_RenderText_Blended(mFont->getFontTTF(), mText.c_str(), 0, color);
		SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);

		SDL_FRect destination;
		destination.w = surface->w * mScaleX;
		destination.h = surface->h * mScaleY;
		destination.x = mX;
		destination.y = mY;
		SDL_DestroySurface(surface);

		SDL_RenderTexture(renderer, texture, nullptr, &destination);
		SDL_DestroyTexture(texture);
	}
}