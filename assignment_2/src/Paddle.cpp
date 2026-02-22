#include "Config.h"
#include "Paddle.h"

Paddle::Paddle()
    : mX(Config::WindowWidth - 50)
    , mY(Config::WindowHeight - 20 - 10)
    , mWidth(100)
    , mHeight(20)
{}

Paddle::~Paddle()
{}

void Paddle::ProcessInput(int mouseX) {
    mX = static_cast<float>(mouseX) - (mWidth * 0.5f);
}

void Paddle::Update() {
    if (mX < 0) mX = 0.0f;
    if (mX > Config::WindowWidth - mWidth) mX = static_cast<float>(Config::WindowWidth) - mWidth;
}

void Paddle::Render(SDL_Renderer* renderer) {
    SDL_Rect paddleRect = {static_cast<int>(mX), static_cast<int>(mY), mWidth, mHeight};
    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
    SDL_RenderFillRect(renderer, &paddleRect);
}

float Paddle::GetX() const {
    return mX;
}

float Paddle::GetY() const {
    return mY;
}

int Paddle::GetWidth() const {
    return mWidth;
}

int Paddle::GetHeight() const {
    return mHeight;
}
