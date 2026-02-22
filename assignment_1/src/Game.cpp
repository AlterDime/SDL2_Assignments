#include "Config.h"
#include "Game.h"

Game::Game() 
    : mWindow(nullptr)
    , mRenderer(nullptr)
    , mIsRunning(false)
    , mTicksCount(0)
{
}

Game::~Game() {
    Shutdown();
}

bool Game::Initialize() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        SDL_Log("SDL Init Failed: %s", SDL_GetError());
        return false;
    }

    mWindow = SDL_CreateWindow(
        "Assignment 1: Moving Square - [Swastik Nath]",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        Config::WindowWidth,
        Config::WindowHeight,
        SDL_WINDOW_SHOWN
    );

    if (!mWindow) {
        SDL_Log("SDL Window Creation Failed: %s", SDL_GetError());
        SDL_Quit();
        return false;
    }

    mRenderer = SDL_CreateRenderer(
        mWindow,
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );

    if (!mRenderer) {
        SDL_Log("SDL Renderer Creation Failed: %s", SDL_GetError());
        SDL_DestroyWindow(mWindow);
        mWindow = nullptr;
        SDL_Quit();
        return false;
    }

    mIsRunning = true;
    mTicksCount = 0;

    mPlayer = Player();

    return true;
}

void Game::ProcessInput() {
    SDL_Event event;

    while (SDL_PollEvent(&event) != 0) {
        if (event.type == SDL_QUIT) {
            mIsRunning = false;
        }
    }

    const Uint8* keyboardState = SDL_GetKeyboardState(NULL);
    mPlayer.ProcessInput(keyboardState);

}

void Game::Update(float deltaTime) {
    mPlayer.Update(deltaTime);
}

void Game::Render() {
    SDL_SetRenderDrawColor(mRenderer, 0, 0, 0, 255);
    SDL_RenderClear(mRenderer);

    mPlayer.Render(mRenderer);

    SDL_RenderPresent(mRenderer);
}

void Game::RunLoop() {
    Uint32 lastTime = SDL_GetTicks();

    while (mIsRunning) {
        Uint32 currentTime = SDL_GetTicks();
        float deltaTime = (currentTime - lastTime) / 1000.0f;
        lastTime = currentTime;

        if (deltaTime > 0.05f) deltaTime = 0.05f;

        ProcessInput();
        Update(deltaTime);
        Render();

        mTicksCount++;
    }
}

void Game::Shutdown() {
    if (mRenderer) {
        SDL_DestroyRenderer(mRenderer);
        mRenderer = nullptr;
    }

    if (mWindow) {
        SDL_DestroyWindow(mWindow);
        mWindow = nullptr;
    }

    if (SDL_WasInit(SDL_INIT_VIDEO)) {
        SDL_Quit();
    }
}
