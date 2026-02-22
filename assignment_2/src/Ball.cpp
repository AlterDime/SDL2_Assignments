#include "Config.h"
#include "Ball.h"
#include <cmath>
#include <random>

Ball::Ball()
    : mX(Config::WindowWidth / 2.0f)
    , mY(Config::WindowHeight / 2.0f)
    , mVelocityX(0.0f)
    , mVelocityY(0.0f)
    , mWidth(20)
    , mHeight(20)
{
    Reset();
}

Ball::~Ball()
{}

void Ball::Reset() {
    mX = Config::WindowWidth / 2.0f;
    mY = Config::WindowHeight / 2.0f;

    static std::random_device rd;
    static std::mt19937 gen(rd());

    std::uniform_real_distribution<float> angleDist(30.0f, 60.0f);
    float angleDegrees = angleDist(gen);
    float angleRadians = angleDegrees * 3.14159265f / 180.0f;

    std::uniform_int_distribution<int> dirDist(0, 1);
    int horizontalDirection = dirDist(gen);
    int verticalDirection = dirDist(gen);

    float dirX = std::cos(angleRadians);
    float dirY = std::sin(angleRadians);

    if (horizontalDirection == 0)
        dirX *= -1.0f;
    
    if (verticalDirection == 0)
        dirY *= -1.0f;
    
    mVelocityX = dirX * Config::BallMoveSpeed;
    mVelocityY = dirY * Config::BallMoveSpeed;
}

void Ball::Update(float deltaTime) {
    mX += mVelocityX * deltaTime;
    mY += mVelocityY * deltaTime;

    if (mX < 0.0f) {
        mX = 0.0f;
        mVelocityX = std::fabs(mVelocityX);
    }
    if (mY < 0.0f) {
        mY = 0.0f;
        mVelocityY = std::fabs(mVelocityY);
    }
    if (mX > Config::WindowWidth - mWidth) {
        mX = static_cast<float>(Config::WindowWidth - mWidth);
        mVelocityX = -std::fabs(mVelocityX);
    }
}

void Ball::Render(SDL_Renderer* renderer) {
    SDL_Rect rect{
        static_cast<int>(mX),
        static_cast<int>(mY),
        mWidth,
        mHeight
    };
    
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderFillRect(renderer, &rect);
}

float Ball::GetX() const {
    return mX;
}

float Ball::GetY() const {
    return mY;
}

int Ball::GetWidth() const {
    return mWidth;
}

int Ball::GetHeight() const {
    return mHeight;
}

float Ball::GetVelocityX() const {
    return mVelocityX;
}

float Ball::GetVelocityY() const {
    return mVelocityY;
}

void Ball::SetPosition(float x, float y) {
    mX = x;
    mY = y;
}

void Ball::SetVelocity(float velocityX, float velocityY) {
    mVelocityX = velocityX;
    mVelocityY = velocityY;
}
