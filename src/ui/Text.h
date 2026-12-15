#pragma once
#include <iostream>
#include "UIElement.h"
#include <SDL3_ttf/SDL_ttf.h>
#include "Font.h"

namespace engine::ui 
{
	class Text : public UIElement
	{
	public:
		Text(const std::string& text, Font* font, float x = 0, float y = 0, float scaleX = 1, float scaleY = 1);
		~Text() = default;

		void draw(SDL_Renderer* renderer) override;

	private:
		std::string mText;
		Font* mFont = nullptr;
		float mX, mY;
		float mScaleX, mScaleY;
	};
}