#pragma once

#include "Tracked.h"
#include "Color.h"
#include "DrawTypes.h"
#include "RenderContext.h"
#include "TextureManager.h"

#include "Vector2.h"
#include "Sprite.h"

namespace engine::graphics
{
	class GraphicsSystem : public memory::Tracked
	{
	public:
		GraphicsSystem() = default;
		~GraphicsSystem();

		bool init(RenderContext* renderContext, TextureManager* textureManager);
		void cleanup();

		void draw(Quad quad, const math::Vector2& position, const math::Vector2& scale, float angle);

		void clearToColor(const color::Color& color);
		void flip();

	private:
		RenderContext* mRenderContext = nullptr;
		TextureManager* mTextureManager = nullptr;

		SDL_FRect toSDLRect(Rect rect);
	};
}