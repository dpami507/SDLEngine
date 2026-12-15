#pragma once
#include <iostream>
#include <unordered_map>
#include "UIElement.h"
#include <SDL3_ttf/SDL_ttf.h>

namespace engine::ui
{
	class Canvas : public engine::memory::Tracked
	{
	public:
		Canvas();
		~Canvas();

	private:
		std::unordered_map<std::string, UIElement*> mElements;
	};

}