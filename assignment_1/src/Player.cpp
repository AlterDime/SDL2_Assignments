#include "Config.h"
#include "Player.h"

Player::Player()
    : mX(Config::WindowWidth / 2.0f)
    , mY(Config::WindowHeight / 2.0f)
    , mVelocityX(0.0f)
    , mVelocityY(0.0f)
    , mWidth(50)
    , mHeight(50)
{
}

void Player::ProcessInput(const Uint8* keyboardState)
{
    mVelocityX = 0.0f;
    mVelocityY = 0.0f;

    float dirX = 0.0f;
    float dirY = 0.0f;

    if (keyboardState[SDL_SCANCODE_W]) dirY -= 1.0f;
    if (keyboardState[SDL_SCANCODE_S]) dirY += 1.0f;
    if (keyboardState[SDL_SCANCODE_A]) dirX -= 1.0f;
    if (keyboardState[SDL_SCANCODE_D]) dirX += 1.0f;

    float length = sqrtf(dirX * dirX + dirY * dirY);

    if (length > 0.0f) {
        dirX /= length;
        dirY /= length;
    }

    mVelocityX = dirX * Config::PlayerMoveSpeed;
    mVelocityY = dirY * Config::PlayerMoveSpeed;
}

void Player::Update(float deltaTime)
{
    mX += mVelocityX * deltaTime;
    mY += mVelocityY * deltaTime;

    if (mX < 0) mX = 0;
    if (mY < 0) mY = 0;

    if (mX > Config::WindowWidth - mWidth) mX = Config::WindowWidth - mWidth;
    if (mY > Config::WindowHeight - mHeight) mY = Config::WindowHeight - mHeight;
}

void Player::Render(SDL_Renderer* renderer)
{
    SDL_Rect rect{
        static_cast<int>(mX),
        static_cast<int>(mY),
        mWidth,
        mHeight
    };

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &rect);
}
