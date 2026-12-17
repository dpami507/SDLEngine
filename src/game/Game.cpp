#include "Game.h"

#include "Timer.h"
#include "DeltaTime.h"

#include "UIEngine.h"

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
// - Create network folder
// - Move Asio to network folder
// - Implement Componet Pattern
// - Have Canvas create one large sprite to be drawn (canvas can store )
// - Texture Manager use Memory Manager for textures and surfaces
//

Game* Game::createInstance()
{
    mpsInstance = new Game();
    return mpsInstance;
}
Game* Game::instnace()
{
    if (mpsInstance == nullptr)
    {
        createInstance();
    }
    return mpsInstance;
}
void Game::removeInstance()
{
    delete mpsInstance;
    mpsInstance = nullptr;
}

// Initialize the Game
bool Game::init(const uint32_t& width, const uint32_t& height, const uint32_t& gameFPS)
{
    Debug::warn() << "Initializing Game";

    //Set game variables
    setFPS(gameFPS);

    //Create manager
    mRenderContext = new RenderContext();
    mGameObjectManager = new GameObjectManager();
    mGraphicsSystem = new GraphicsSystem();
    mSoundManager = new SoundManager();
    mMemoryManager = new MemoryManager();
    mInputTranslator = new InputTranslator();
    mTextureManager = new TextureManager();

    bool init = true;
    init &= mMemoryManager->init({ GAME_OBJ_SIZE, AUDIO_CLIP_SIZE }, { MAX_GAME_OBJ_COUNT, MAX_AUDIO_CLIPS });
    init &= mRenderContext->init(width, height);
    init &= mTextureManager->init(mRenderContext);
    init &= mGraphicsSystem->init(mRenderContext, mTextureManager);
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
// Cleanup managers and Game
void Game::cleanup()
{
    //Clean up managers
    delete mGameObjectManager;
    mGameObjectManager = nullptr;

    delete mInputTranslator;
    mInputTranslator = nullptr;

    delete mSoundManager;
    mSoundManager = nullptr;

    delete mGraphicsSystem;
    mGraphicsSystem = nullptr;

    delete mTextureManager;
    mTextureManager = nullptr;

    delete mRenderContext;
    mRenderContext = nullptr;

    delete mMemoryManager;
    mMemoryManager = nullptr;
}
void Game::doLoop()
{
    // Load sounds
    mSoundManager->loadAudio("explosion", "resources/explosion.wav");

    // Register Textures
    mTextureManager->registerTexture("dvd", "resources/dvd.png");

    // Create player
    Sprite* sprite = new Sprite("dvd", 256, 116);
    GameObject* player = mGameObjectManager->instantiate();
    player->setSprite(sprite);

    // Set variables
    player->transform.position = Vector2(10, 10);
    player->transform.rotationAngle = 0;
    player->transform.scale = Vector2(.5, .5);
    Vector2 dir = Vector2(1, 1);
    double speed = 500;

    // Create Timer
    Timer frameTimer;
    DeltaTime deltaTime;

    UIEngine::init();
    Font mFont("resources/roboto.ttf", 50);
    Text mText("Hello World!", &mFont, { 100, 100 }, { 1, 1 }, { 0, 255, 0, 255 });
    Text mText2("Goodbye World!", &mFont, { 100, 400 }, { 1, 1 }, { 255, 0, 0, 255 });

    deltaTime.start();
    while (mRunning) {
        // Start timer
        frameTimer.start();
        deltaTime.update();

        // Clear the screen to a color
        mGraphicsSystem->clearToColor({ 0, 0, 0, 255 });

        EventSystem::instance()->update();

        player->transform.rotationAngle += deltaTime.get() * speed;

        // Change direction if we hit a wall
        if (player->transform.position.y > mRenderContext->getScreenHeight() - player->sprite()->height() * player->transform.scale.y)
        {
            dir.y = -1;
            player->sprite()->setColor(Color::getRandColor());
            mSoundManager->playAudio("explosion");
        }
        if (player->transform.position.x > mRenderContext->getScreenWidth() - player->sprite()->width() * player->transform.scale.x)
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

        //take the normalized direction and multiply it by the speed
        player->transform.position += dir.normalized() * speed * deltaTime.get();

        //Update then draw player
        player->update();

        mGraphicsSystem->draw(player->sprite()->toQuad(), player->transform.position, player->transform.scale, player->transform.rotationAngle);

        //mText.draw(mGraphicsSystem->getRenderer());
        //mText2.draw(mGraphicsSystem->getRenderer());

        //flip
        mGraphicsSystem->flip();

        //Sleep until end of frame length
        frameTimer.sleepUntil(mTargetFrameLengthMS);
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