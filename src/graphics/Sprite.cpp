#include "Sprite.h"
#include "GraphicsSystem.h"

using namespace engine::color;
using namespace engine::math;

namespace engine::graphics
{
	Sprite::Sprite(const std::string& filePath, float width, float height)
	{
		//Set width and height
		mWidth = width;
		mHeight = height;

		//Load image and create texture
		mSurface = SDL_LoadPNG(filePath.c_str());
	}
	Sprite::~Sprite()
	{
		//If there is a surface kill it
		if (mSurface != nullptr)
			SDL_DestroySurface(mSurface);
		//If there is a texture kill it
		if (mTexture != nullptr)
			SDL_DestroyTexture(mTexture);
	}
}