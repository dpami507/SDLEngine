#include <iostream>
#include <SDL3_ttf/SDL_ttf.h>
#include <Tracked.h>

// Included so all of UI is available by including this
#include "Font.h"
#include "Canvas.h"
#include "Text.h"

namespace engine::ui {
	class UIEngine : public engine::memory::Tracked
	{
	public:
		UIEngine() = default;
		~UIEngine() = default;

		static void init();
		static void cleanup();

	private:

	};
	void UIEngine::init()
	{
		TTF_Init();
	}
	void UIEngine::cleanup()
	{
		TTF_Quit();
	}
}