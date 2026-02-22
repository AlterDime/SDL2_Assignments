#include "HUD.h"

HUD::HUD()
    : mScore(0)
{}

HUD::~HUD()
{}

void HUD::Reset() {
    mScore = 0;
}

void HUD::IncrementScore() {
    ++mScore;
}

void HUD::Render(SDL_Renderer* renderer) const {
    const int displayedScore = (mScore > 10) ? 10 : mScore;
    const int squareSize = 10;
    const int spacing = 4;
    const int topPadding = 10;
    const int leftPadding = 10;

    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);

    for (int i = 0; i < displayedScore; ++i) {
        SDL_Rect rect{
            leftPadding + (i * (squareSize + spacing)),
            topPadding,
            squareSize,
            squareSize
        };
        SDL_RenderFillRect(renderer, &rect);
    }
}
