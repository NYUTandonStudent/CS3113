#include "Menu.h"

Menu::Menu()                                      : Scene{ {}, nullptr } {}
Menu::Menu(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}

Menu::~Menu() {}

void Menu::initialise()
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

void Menu::update(float deltaTime)
{
    if (IsKeyPressed(KEY_ENTER)) mGameState.nextSceneID = LEVEL_A;
}

void Menu::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    DrawText("Pac-Man", mOrigin.x - 200, 20, 100, YELLOW);

    DrawText("Use W, A, S, and D to move Pac-Man.", 25, 120, 25, WHITE);
    DrawText("Reach the green checkpoint in each level without hitting any ghosts.", 25, 160, 25, WHITE);
    DrawText("You have 3 lives to finish all 3 levels.", 25, 200, 25, WHITE);
    DrawText("Press ENTER to start or Q to quit.", 25, 240, 25, WHITE);
}

void Menu::shutdown()
{
}