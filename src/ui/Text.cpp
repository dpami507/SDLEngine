#include "Text.h"

namespace engine::ui
{
	Text::Text(const std::string& text, Font* font, const engine::math::Vector2& position, const engine::math::Vector2& scale, const engine::color::Color& color)
		: mText(text), mFont(font), mPosition(position), mScale(scale), mColor(color)
	{
	}
	void Text::draw(SDL_Renderer* renderer)
	{
		TTF_ImageType type;
		SDL_Surface* glyph = TTF_GetGlyphImage(mFont->getFontTTF(), 'A', &type);
		SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, glyph);

		SDL_FRect destination;
		destination.w = glyph->w * mScale.x;
		destination.h = glyph->h * mScale.y;
		destination.x = mPosition.x;
		destination.y = mPosition.y;
		SDL_DestroySurface(glyph);

		SDL_RenderTexture(renderer, texture, nullptr, &destination);
		SDL_DestroyTexture(texture);
	}
	graphics::Quad Text::toQuad() {
		graphics::Quad quad;
		return quad;
	}
}