#pragma once

#include "Tracked.h"
#include "Color.h"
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

		void drawSprite(const Sprite& sprite, const math::Vector2& position, float angle);

		void clearToColor(const color::Color& color);
		void flip();

	private:
		RenderContext* mRenderContext = nullptr;
		TextureManager* mTextureManager = nullptr;
	};
}