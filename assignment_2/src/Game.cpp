#include "Config.h"
#include "Game.h"
#include <cmath>

Game::Game()
    : mWindow(nullptr)
    , mRenderer(nullptr)
    , mIsRunning(false)
    , mTicksCount(0)
{}


Game::~Game() {
    Shutdown();
}

bool Game::Initialize() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        SDL_Log("SDL Init Failed: %s", SDL_GetError());
        return false;
    }

    mWindow = SDL_CreateWindow(
        "Assignment 2: Bouncy Rectangle - [Swastik Nath]",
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

    mPaddle = Paddle();
    mBall = Ball();
    mHUD = HUD();

    SDL_ShowCursor(SDL_DISABLE);

    return true;
}

void Game::ProcessInput() {
    SDL_Event event;

    while (SDL_PollEvent(&event) != 0) {
        if (event.type == SDL_QUIT) {
            mIsRunning = false;
        }
        if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_r) {
            mBall.Reset();
            mHUD.Reset();
        }
    }

    int mouseX;
    SDL_GetMouseState(&mouseX, nullptr);
    mPaddle.ProcessInput(mouseX);

}

void Game::Update(float deltaTime) {
    mPaddle.Update();
    mBall.Update(deltaTime);

    const float ballX = mBall.GetX();
    const float ballY = mBall.GetY();
    const float ballW = static_cast<float>(mBall.GetWidth());
    const float ballH = static_cast<float>(mBall.GetHeight());

    const float paddleX = mPaddle.GetX();
    const float paddleY = mPaddle.GetY();
    const float paddleW = static_cast<float>(mPaddle.GetWidth());
    const float paddleH = static_cast<float>(mPaddle.GetHeight());

    const bool intersects =
        ballX < (paddleX + paddleW) &&
        (ballX + ballW) > paddleX &&
        ballY < (paddleY + paddleH) &&
        (ballY + ballH) > paddleY;

    if (intersects && mBall.GetVelocityY() > 0.0f) {
        mBall.SetPosition(ballX, paddleY - ballH);
        mHUD.IncrementScore();

        const float ballCenterX = ballX + (ballW * 0.5f);
        const float paddleCenterX = paddleX + (paddleW * 0.5f);
        const float offset = (ballCenterX - paddleCenterX) / (paddleW * 0.5f);
        const float clampedOffset = (offset < -1.0f) ? -1.0f : (1.0f < offset) ? 1.0f : offset;

        constexpr float kPi = 3.14159265f;
        constexpr float kMaxBounceAngleRadians = (75.0f * kPi) / 180.0f;

        const float bounceAngle = clampedOffset * kMaxBounceAngleRadians;
        const float currentVelocityX = mBall.GetVelocityX();
        const float currentVelocityY = mBall.GetVelocityY();
        const float speed = std::sqrt((currentVelocityX * currentVelocityX) + (currentVelocityY * currentVelocityY));

        const float newVelocityX = speed * std::sin(bounceAngle);
        const float newVelocityY = -speed * std::cos(bounceAngle);
        mBall.SetVelocity(newVelocityX, newVelocityY);
    }

    if ((mBall.GetY() + static_cast<float>(mBall.GetHeight())) > Config::WindowHeight) {
        SDL_Delay(1000);
        mBall.Reset();
        mHUD.Reset();
    }
}

void Game::Render() {
    SDL_SetRenderDrawColor(mRenderer, 0, 0, 0, 255);
    SDL_RenderClear(mRenderer);

    mBall.Render(mRenderer);
    mPaddle.Render(mRenderer);
    mHUD.Render(mRenderer);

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
    SDL_ShowCursor(SDL_ENABLE);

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
