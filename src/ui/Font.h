#pragma once
#include <iostream>
#include <SDL3_ttf/SDL_ttf.h>
#include "Tracked.h"

namespace engine::ui {
	class Font : public memory::Tracked
	{
	public:
		~Font();

	protected:
		TTF_Font* getFontTTF() const { return mFont; }
		Font(std::string fontFile, float fontSize);

	private:
		TTF_Font* mFont;

		friend class Text;
		friend class FontManager;
	};
}