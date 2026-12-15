#include "Font.h"

namespace engine::ui {
	Font::Font(std::string fontFile, float fontSize)
	{
		mFont = TTF_OpenFont(fontFile.c_str(), fontSize);
	}
	Font::~Font()
	{
		TTF_CloseFont(mFont);
	}
}