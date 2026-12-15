#pragma once
#include <iostream>
#include "Tracked.h"
#include <SDL3/SDL.h>

namespace engine::ui
{
	class UIElement : public engine::memory::Tracked
	{
	public:
		UIElement() = default;
		virtual ~UIElement() = 0;
		virtual void draw(SDL_Renderer* renderer) = 0;
	private:
	};
	inline UIElement::~UIElement() {}
}