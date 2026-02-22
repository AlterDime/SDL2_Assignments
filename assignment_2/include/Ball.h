#pragma once
#include <SDL2/SDL.h>

class Ball {
    public:
        Ball();
        ~Ball();

        void Reset();
        void Update(float deltaTime);
        void Render(SDL_Renderer* renderer);

        float GetX() const;
        float GetY() const;
        int GetWidth() const;
        int GetHeight() const;
        float GetVelocityX() const;
        float GetVelocityY() const;
        void SetPosition(float x, float y);
        void SetVelocity(float velocityX, float velocityY);
    
    private:
        float mX;
        float mY;
        
        float mVelocityX;
        float mVelocityY;

        int mWidth;
        int mHeight;
};
