#include "SDL3/SDL_render.h"
#include "SDL3/SDL_init.h"

#include "Tracked.h"
#include "Debug.h"
#include "Color.h"

#include "Vector2.h"
#include "Sprite.h"

namespace engine::graphics
{
	class GraphicsSystem : public engine::memory::Tracked
	{
	public:
		GraphicsSystem() = default;
		~GraphicsSystem();

		bool init(uint32_t width, uint32_t height);
		void cleanup();

		inline uint32_t getWindowHeight() const { return mScreenHeight; };
		inline uint32_t getWindowWidth() const { return mScreenWidth; };

		void drawSprite(Sprite& sprite, const engine::math::Vector2& position, float angle);

		void clearToColor(const engine::color::Color& color);
		void flip();

		SDL_Renderer* getRenderer() { return mRenderer; }
	private:
		SDL_Window* mWindow;
		SDL_Renderer* mRenderer;

		friend class Sprite;
		SDL_Window* getWindow() { return mWindow; }

		uint32_t mScreenWidth;
		uint32_t mScreenHeight;
	};
}