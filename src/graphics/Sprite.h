#pragma once
#include <iostream>

#include "Tracked.h"
#include "Vector2.h"
#include "Color.h"
#include "DrawTypes.h"

struct Transform;

namespace engine::graphics
{
	class Sprite : public memory::Tracked
	{
	public:
		Sprite(const std::string& textureKey, float width, float height);
		~Sprite() = default;

		unsigned int width() const { return mWidth; }
		unsigned int height() const { return mHeight; }
		math::Vector2 size() const { return math::Vector2(mWidth, mHeight); }

		inline void setColor(const color::Color& color) { mColor = color; }
		inline color::Color getColor() const { return mColor; }

		std::string getTextureKey() const { return mTextureKey; }
		Quad toQuad(const Transform& transform) const;

	private:
		color::Color mColor;
		std::string mTextureKey;

		int mWidth;
		int mHeight;
	};
}
