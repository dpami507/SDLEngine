#include <iostream>
#include <SDL3_ttf/SDL_ttf.h>

namespace engine::ui {
	class UIEngine
	{
	public:
		UIEngine();
		~UIEngine();

		static UIEngine* createInstance();
		static UIEngine* instnace();
		static void removeInstance();

		static void init();
		static void cleanup();

	private:
		static UIEngine* mpsInstance;
	};

	UIEngine* UIEngine::mpsInstance = nullptr;

	UIEngine* UIEngine::createInstance()
	{
		mpsInstance = new UIEngine();
		return mpsInstance;
	}
	UIEngine* UIEngine::instnace()
	{
		if (mpsInstance == nullptr)
		{
			createInstance();
		}

		return mpsInstance;
	}
	void UIEngine::removeInstance()
	{
		delete mpsInstance;
		mpsInstance = nullptr;
	}

	void UIEngine::init()
	{
		TTF_Init();
	}
	void UIEngine::cleanup()
	{
		TTF_Quit();
	}

	UIEngine::UIEngine()
	{
	}

	UIEngine::~UIEngine()
	{
	}
}