#include "Game.h"

#include "Timer.h"
#include "DeltaTime.h"

#include "UIEngine.h"
#include "Font.h"
#include "Canvas.h"
#include "Text.h"

using namespace engine::debug;
using namespace engine::math;
using namespace engine::color;
using namespace engine::audio;
using namespace engine::memory;
using namespace engine::graphics;
using namespace engine::time;
using namespace engine::ui;

Game* Game::mpsInstance = nullptr;

const uint8_t GAME_OBJ_SIZE = sizeof(GameObject);
const uint16_t MAX_GAME_OBJ_COUNT = 16;

const uint8_t AUDIO_CLIP_SIZE = SoundManager::getAudioSizeof();
const uint16_t MAX_AUDIO_CLIPS = 16;

// TODO
// - Font Manager using Memory manager
// - Implement Canvas'
// - Implement Buttons
// - Implement Color and Vector2 into Text
// - Create network folder
// - Move Asio to network folder
// - Implement Componet Pattern
//

//Create static instance
Game* Game::createInstance()
{
    mpsInstance = new Game();
    return mpsInstance;
}
//Get static instance
Game* Game::instnace()
{
    if (mpsInstance == nullptr)
    {
        createInstance();
    }
    return mpsInstance;
}
//Remove and cleanup static instance
void Game::removeInstance()
{
    delete mpsInstance;
    mpsInstance = nullptr;
}

//Initialize the Game
bool Game::init(const uint32_t& width, const uint32_t& height, const uint32_t& gameFPS)
{
    Debug::warn() << "Initializing Game";

    //Set game variables
    setFPS(gameFPS);

    //Create manager
    mGameObjectManager = new GameObjectManager();
    mGraphicsSystem = new GraphicsSystem();
    mSoundManager = new SoundManager();
    mMemoryManager = new MemoryManager();
    mInputTranslator = new InputTranslator();

    bool init = true;
    init &= mMemoryManager->init({ GAME_OBJ_SIZE, AUDIO_CLIP_SIZE }, { MAX_GAME_OBJ_COUNT, MAX_AUDIO_CLIPS });
    init &= mGraphicsSystem->init(width, height);
    init &= mGameObjectManager->init(mMemoryManager);
    init &= mSoundManager->init(mMemoryManager);
    mInputTranslator->init();

    if (init == false)
    {
        mRunning = false;
        Debug::error() << "Game Initialization Failed";
        return false;
    }

    EventSystem::instance()->addListener(APP_QUIT_EVENT, this);

    //It worked!
    mRunning = true;
    Debug::success() << "Game Initialized";
    return true;

}
//Cleanup managers and Game
void Game::cleanup()
{
    //Clean up managers
    delete mGameObjectManager;
    mGameObjectManager = nullptr;

    delete mGraphicsSystem;
    mGraphicsSystem = nullptr;

    delete mSoundManager;
    mSoundManager = nullptr;

    delete mMemoryManager;
    mMemoryManager = nullptr;

    delete mInputTranslator;
    mInputTranslator = nullptr;
}
void Game::doLoop()
{
    //Load sounds
    mSoundManager->loadAudio("explosion", "resources/explosion.wav");

    //Create player
    Sprite* sprite = new Sprite(mGraphicsSystem, "resources/dvd.png", 125, 58);
    GameObject* player = mGameObjectManager->instantiate();
    player->setSprite(sprite);

    //Square variables
    Vector2 dir = Vector2(1, 1);

    player->transform.position = Vector2(10, 10);

    //Keep speed the same for all fps
    double speed = 450;

    //Get array of keys and their state
    const bool* keys = SDL_GetKeyboardState(nullptr);

    //Create Timer
    Timer frameTimer;
    DeltaTime deltaTime;

    UIEngine::init();
    Font mFont("resources/roboto.ttf", 50);

    Text mText("Hello World!", &mFont, 100, 100);

    deltaTime.start();
    while (mRunning) {
        //Start timer
        frameTimer.start();
        deltaTime.update();

        //Clear the screen to a color
        mGraphicsSystem->clearToColor({ 0, 0, 0, 255 });

        EventSystem::instance()->update();

        //Change direction if we hit a wall
        if (player->transform.position.y > mGraphicsSystem->getWindowHeight() - player->sprite()->height())
        {
            dir.y = -1;
            player->sprite()->setColor(Color::getRandColor());
            mSoundManager->playAudio("explosion");
        }
        if (player->transform.position.x > mGraphicsSystem->getWindowWidth() - player->sprite()->width())
        {
            dir.x = -1;
            player->sprite()->setColor(Color::getRandColor());
            mSoundManager->playAudio("explosion");
        }
        if (player->transform.position.y < 0)
        {
            dir.y = 1;
            player->sprite()->setColor(Color::getRandColor());
            mSoundManager->playAudio("explosion");
        }
        if (player->transform.position.x < 0)
        {
            dir.x = 1;
            player->sprite()->setColor(Color::getRandColor());
            mSoundManager->playAudio("explosion");
        }

        mText.draw(mGraphicsSystem->getRenderer());

        //take the normalized direction and multiply it by the speed
        player->transform.position += dir.normalized() * speed * deltaTime.get();

        //Update then draw player
        player->update();
        player->draw();

        //flip
        mGraphicsSystem->flip();

        //Sleep until end of frame length
        frameTimer.sleepUntilElapsed(mTargetFrameLengthMS);
    }

    delete sprite;
}

void Game::setFPS(uint32_t FPS)
{
    mFPS = FPS;
    mTargetFrameLengthMS = 1000.0 / FPS;
}
void Game::handleEvent(const Event& event)
{
    if (event.getType() == APP_QUIT_EVENT)
    {
        Debug::warn() << "Quiting...";
        stop();
    }
}

Game::Game()
{
    
}
Game::~Game()
{
    cleanup();
}