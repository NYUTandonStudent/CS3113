#include "Win.h"

Win::Win()                                        : Scene{ {}, nullptr } {}
Win::Win(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}

Win::~Win() {}

void Win::initialise()
{
    mGameState.nextSceneID = NO_SCENE;
    mGameState.ghostCount = 0;

    for (int i = 0; i < 12; i++)
    {
        mGameState.ghosts[i] = nullptr;
    }

    mGameState.pacMan = nullptr;
    mGameState.checkpoint = nullptr;
    mGameState.map = nullptr;
}

void Win::update(float deltaTime)
{
    if (IsKeyPressed(KEY_ENTER)) mGameState.nextSceneID = MENU;
}

void Win::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));
    DrawText("You Win!", mOrigin.x - 200, mOrigin.y - 50, 100, GREEN);
    DrawText("Press ENTER to return to menu or Q to quit.", mOrigin.x - 250, mOrigin.y + 50, 25, WHITE);
}

void Win::shutdown()
{
}