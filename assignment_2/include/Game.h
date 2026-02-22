#pragma once
#include <SDL2/SDL.h>
#include "Ball.h"
#include "HUD.h"
#include "Paddle.h"

class Game {
public:
    Game();
    ~Game();

    bool Initialize();
    void RunLoop();
    void Shutdown();

private:
    void ProcessInput();
    void Update(float deltaTime);
    void Render();

    SDL_Window* mWindow;
    SDL_Renderer* mRenderer;
    bool mIsRunning;
    Uint32 mTicksCount;

    Ball mBall;
    HUD mHUD;
    Paddle mPaddle;
};
