#include "Lose.h"

Lose::Lose()                                      : Scene{ {}, nullptr } {}
Lose::Lose(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}

Lose::~Lose() {}

void Lose::initialise()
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

void Lose::update(float deltaTime)
{
    if (IsKeyPressed(KEY_ENTER)) mGameState.nextSceneID = MENU;
}

void Lose::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));
    DrawText("You Lose!", mOrigin.x - 225, mOrigin.y - 50, 100, RED);
    DrawText("Press ENTER to return to menu or Q to quit.", mOrigin.x - 250, mOrigin.y + 50, 25, WHITE);
}

void Lose::shutdown()
{
}