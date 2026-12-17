#include "Text.h"

namespace engine::ui
{
	Text::Text(const std::string& text, Font* font, const engine::math::Vector2& position, const engine::math::Vector2& scale, const engine::color::Color& color)
		: mText(text), mFont(font), mPosition(position), mScale(scale), mColor(color)
	{
	}
	void Text::draw(SDL_Renderer* renderer)
	{
		SDL_Surface* surface = TTF_RenderText_Blended(mFont->getFontTTF(), mText.c_str(), 0, SDL_Color(mColor.getRed(), mColor.getGreen(), mColor.getBlue(), mColor.getAlpha()));
		SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);

		SDL_FRect destination;
		destination.w = surface->w * mScale.x;
		destination.h = surface->h * mScale.y;
		destination.x = mPosition.x;
		destination.y = mPosition.y;
		SDL_DestroySurface(surface);

		SDL_RenderTexture(renderer, texture, nullptr, &destination);
		SDL_DestroyTexture(texture);
	}
}