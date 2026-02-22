#pragma once
#include <SDL2/SDL.h>

class Player
{
public:
    Player();

    void ProcessInput(const Uint8* keyboardState);
    void Update(float deltaTime);
    void Render(SDL_Renderer* renderer);

private:
    float mX;
    float mY;
    
    float mVelocityX;
    float mVelocityY;

    int mWidth;
    int mHeight;
};
