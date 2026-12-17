#pragma once
#include "Tracked.h"
#include <SDL3/SDL_render.h>

#include <DrawTypes.h>

namespace engine::ui
{
	class UIElement : public memory::Tracked
	{
	public:
		UIElement() = default;
		virtual ~UIElement() = 0;
		virtual void draw(SDL_Renderer* renderer) = 0;
		virtual graphics::Quad toQuad() = 0;
	private:
	};
	inline UIElement::~UIElement() {}
}