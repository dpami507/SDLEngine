#pragma once
#include <SDL3_ttf/SDL_ttf.h>

#include "UIElement.h"
#include <Vector2.h>
#include <Color.h>
#include "Font.h"

namespace engine::ui 
{
	class Text : public UIElement
	{
	public:
		Text(const std::string& text, Font* font, const engine::math::Vector2& position = engine::math::Vector2(), const engine::math::Vector2& scale = engine::math::Vector2(1.0), const engine::color::Color& color = engine::color::Color());
		~Text() = default;

		void draw(SDL_Renderer* renderer) override;
		graphics::Quad toQuad() override;

	private:
		std::string mText;
		Font* mFont = nullptr;
		engine::math::Vector2 mPosition, mScale;
		engine::color::Color mColor;
	};
}
