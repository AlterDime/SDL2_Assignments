#pragma once
#include <SDL2/SDL.h>

class HUD {
public:
    HUD();
    ~HUD();

    void Reset();
    void IncrementScore();
    void Render(SDL_Renderer* renderer) const;

private:
    int mScore;
};
