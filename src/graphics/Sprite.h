#pragma once
#include "SDL3/SDL_render.h"
#include <iostream>

#include "Tracked.h"
#include "Vector2.h"
#include "Color.h"

namespace engine::graphics
{
	class GraphicsSystem;

	class Sprite : public memory::Tracked
	{
	public:
		Sprite(const std::string& filePath, float width, float height);
		~Sprite();

		unsigned int width() const { return mWidth; }
		unsigned int height() const { return mHeight; }
		math::Vector2 size() const { return math::Vector2(mWidth, mHeight); }

		void setColor(const color::Color& color) { mColor = color; }

	protected:
		SDL_Surface* mSurface = nullptr;
		SDL_Texture* mTexture = nullptr;

	private:
		color::Color mColor;

		friend class GraphicsSystem;

		int mWidth;
		int mHeight;
	};
}