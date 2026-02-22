#pragma once
#include <SDL2/SDL.h>

class Paddle {
    public:
        Paddle();
        ~Paddle();

        void ProcessInput(int mouseX);
        void Update();
        void Render(SDL_Renderer* renderer);

        float GetX() const;
        float GetY() const;
        int GetWidth() const;
        int GetHeight() const;
    
    private:
        float mX;
        float mY;

        int mWidth;
        int mHeight;
};
