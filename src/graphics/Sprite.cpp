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
}