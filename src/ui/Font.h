#pragma once
#include <iostream>
#include <SDL3_ttf/SDL_ttf.h>
#include "Tracked.h"

namespace engine::ui {
	class Font : public engine::memory::Tracked
	{
	public:
		Font(std::string fontFile, float fontSize);
		~Font();

	protected:
		TTF_Font* getFontTTF() { return mFont; }

	private:
		TTF_Font* mFont;

		friend class Text;
	};
}