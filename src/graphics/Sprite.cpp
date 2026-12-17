#include "Sprite.h"

#include "Transform.h"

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
	Quad Sprite::toQuad(const Transform& transform) const {
		Quad quad;

		quad.color = mColor;
		quad.textureID = mTextureKey;

		float halfWidth = (mWidth / 2) * transform.scale.x;
		float halfHeight = (mHeight / 2) * transform.scale.y;

		quad.srcRect = { 0, 0, (float)mWidth, (float)mHeight };
		quad.destRect = { transform.position.x - halfWidth, transform.position.y - halfHeight, (float)mWidth * transform.scale.x, (float)mHeight * transform.scale.y };
		quad.rotation = transform.rotationAngle;

		return quad;
	}
}