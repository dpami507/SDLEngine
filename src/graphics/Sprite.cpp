#include "Sprite.h"

using namespace engine::color;
using namespace engine::math;

namespace engine::graphics
{
	Sprite::Sprite(const std::string& textureKey, float width, float height)
	{
		//Set width and height
		mWidth = width;
		mHeight = height;

		//Load image and create texture
		mTextureKey = textureKey;
	}
	Quad Sprite::getQuad() const {
		Quad quad;
		quad.color = mColor;
		quad.textureID = mTextureKey;
		quad.srcRect = { 0, 0, (float)mWidth, (float)mHeight };
		quad.destRect = { 0, 0, (float)mWidth, (float)mHeight };
		return quad;
	}
}