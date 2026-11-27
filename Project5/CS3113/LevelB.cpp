#include "LevelB.h"

LevelB::LevelB()                                      : Scene{ {},     nullptr   } {}
LevelB::LevelB(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}

LevelB::~LevelB() {}

void LevelB::initialise()
{
    mGameState.nextSceneID = NO_SCENE;
    mGameState.ghostCount = 12;
    mGameState.checkpointGrowing = true;

    for (int i = 0; i < 12; i++)
    {
        mGameState.ghosts[i] = nullptr;
    }

    /* ----------- MAP ----------- */
    mGameState.map = new Map(
        LEVEL_WIDTH, LEVEL_HEIGHT,   // map grid cols & rows
        (unsigned int *) mLevelData, // grid data
        "assets/game/MazeBlock.png",   // texture filepath
        TILE_DIMENSION,              // tile size
        1, 1,                        // texture cols & rows
        mOrigin                      // in-game origin
    );

    /* ----------- PROTAGONIST ----------- */
    mGameState.pacMan = new Entity(
        { mOrigin.x - 6.0f * TILE_DIMENSION,
          mOrigin.y + 6.0f * TILE_DIMENSION }, // position
        { CHARACTER_DIMENSION, CHARACTER_DIMENSION },              // scale
        "assets/game/PacMan1.png",                      // texture file address
        PLAYER                                       // entity type
    );

    mGameState.pacMan->setSecondTexture("assets/game/PacMan2.png");
    mGameState.pacMan->setFrameSpeed(5);

    mGameState.pacMan->setColliderDimensions({
        mGameState.pacMan->getScale().x * 0.8f,
        mGameState.pacMan->getScale().y * 0.8f
    });

    /* ----------- CHECKPOINT ----------- */
    mGameState.checkpoint = new Entity(
        { mOrigin.x,
          mOrigin.y - 8.0f * TILE_DIMENSION },
        { TILE_DIMENSION, TILE_DIMENSION },
        "assets/game/CheckpointBlock.png",
        BLOCK
    );

    /* ----------- GHOSTS ----------- */

    // Blinky
    mGameState.ghosts[0] = new Entity(
        { mOrigin.x - 2.0f * TILE_DIMENSION,
          mOrigin.y - 3.0f * TILE_DIMENSION },
        { CHARACTER_DIMENSION, CHARACTER_DIMENSION },
        "assets/game/Blinky1.png",
        NPC
    );

    mGameState.ghosts[1] = new Entity(
        { mOrigin.x,
          mOrigin.y - 2.0f * TILE_DIMENSION },
        { CHARACTER_DIMENSION, CHARACTER_DIMENSION },
        "assets/game/Blinky1.png",
        NPC
    );

    mGameState.ghosts[2] = new Entity(
        { mOrigin.x - 5.0f * TILE_DIMENSION,
          mOrigin.y - 6.0f * TILE_DIMENSION },
        { CHARACTER_DIMENSION, CHARACTER_DIMENSION },
        "assets/game/Blinky1.png",
        NPC
    );

    // Clyde
    mGameState.ghosts[3] = new Entity(
        { mOrigin.x + 2.0f * TILE_DIMENSION,
          mOrigin.y - 1.0f * TILE_DIMENSION },
        { CHARACTER_DIMENSION, CHARACTER_DIMENSION },
        "assets/game/Clyde1.png",
        NPC
    );

    mGameState.ghosts[4] = new Entity(
        { mOrigin.x - 2.0f * TILE_DIMENSION,
          mOrigin.y },
        { CHARACTER_DIMENSION, CHARACTER_DIMENSION },
        "assets/game/Clyde1.png",
        NPC
    );

    mGameState.ghosts[5] = new Entity(
        { mOrigin.x + 5.0f * TILE_DIMENSION,
          mOrigin.y - 6.0f * TILE_DIMENSION },
        { CHARACTER_DIMENSION, CHARACTER_DIMENSION },
        "assets/game/Clyde1.png",
        NPC
    );

    // Inky
    mGameState.ghosts[6] = new Entity(
        { mOrigin.x - 2.0f * TILE_DIMENSION,
          mOrigin.y + 1.0f * TILE_DIMENSION },
        { CHARACTER_DIMENSION, CHARACTER_DIMENSION },
        "assets/game/Inky1.png",
        NPC
    );

    mGameState.ghosts[7] = new Entity(
        { mOrigin.x,
          mOrigin.y + 2.0f * TILE_DIMENSION },
        { CHARACTER_DIMENSION, CHARACTER_DIMENSION },
        "assets/game/Inky1.png",
        NPC
    );

    mGameState.ghosts[8] = new Entity(
        { mOrigin.x - 6.0f * TILE_DIMENSION,
          mOrigin.y - 5.0f * TILE_DIMENSION },
        { CHARACTER_DIMENSION, CHARACTER_DIMENSION },
        "assets/game/Inky1.png",
        NPC
    );

    // Pinky
    mGameState.ghosts[9] = new Entity(
        { mOrigin.x + 2.0f * TILE_DIMENSION,
          mOrigin.y + 3.0f * TILE_DIMENSION },
        { CHARACTER_DIMENSION, CHARACTER_DIMENSION },
        "assets/game/Pinky1.png",
        NPC
    );

    mGameState.ghosts[10] = new Entity(
        { mOrigin.x - 2.0f * TILE_DIMENSION,
          mOrigin.y + 4.0f * TILE_DIMENSION },
        { CHARACTER_DIMENSION, CHARACTER_DIMENSION },
        "assets/game/Pinky1.png",
        NPC
    );

    mGameState.ghosts[11] = new Entity(
        { mOrigin.x + 6.0f * TILE_DIMENSION,
          mOrigin.y - 5.0f * TILE_DIMENSION },
        { CHARACTER_DIMENSION, CHARACTER_DIMENSION },
        "assets/game/Pinky1.png",
        NPC
    );

    for (int i = 0; i < 3; i++)
    {
        mGameState.ghosts[i]->setSecondTexture("assets/game/Blinky2.png");
        mGameState.ghosts[i + 3]->setSecondTexture("assets/game/Clyde2.png");
        mGameState.ghosts[i + 6]->setSecondTexture("assets/game/Inky2.png");
        mGameState.ghosts[i + 9]->setSecondTexture("assets/game/Pinky2.png");
    }

    for (int i = 0; i < mGameState.ghostCount; i++)
    {
        mGameState.ghosts[i]->setFrameSpeed(5);

        mGameState.ghosts[i]->setColliderDimensions({
            mGameState.ghosts[i]->getScale().x * 0.8f,
            mGameState.ghosts[i]->getScale().y * 0.8f
        });

        mGameState.ghosts[i]->setSpeed(100);
    }

    for (int i = 0; i < mGameState.ghostCount; i+=3)
    {
        mGameState.ghosts[i]->setAIType(WANDERER);
        mGameState.ghosts[i]->setAIState(WALKING);
    }

    for (int i = 1; i < mGameState.ghostCount; i+=3)
    {
        mGameState.ghosts[i]->setAIType(TELEPORTER);
        mGameState.ghosts[i]->setAIState(WALKING);
    }

    for (int i = 2; i < mGameState.ghostCount; i+=3)
    {
        mGameState.ghosts[i]->setAIType(FOLLOWER);
        mGameState.ghosts[i]->setAIState(IDLE);
    }

    mGameState.ghosts[1]->setTeleportPosition({
        mOrigin.x - 2.0f * TILE_DIMENSION,
        mOrigin.y - 2.0f * TILE_DIMENSION
    });

    mGameState.ghosts[4]->setTeleportPosition({
        mOrigin.x - 4.0f * TILE_DIMENSION,
        mOrigin.y
    });

    mGameState.ghosts[7]->setTeleportPosition({
        mOrigin.x - 2.0f * TILE_DIMENSION,
        mOrigin.y + 2.0f * TILE_DIMENSION
    });

    mGameState.ghosts[10]->setTeleportPosition({
        mOrigin.x - 4.0f * TILE_DIMENSION,
        mOrigin.y + 4.0f * TILE_DIMENSION
    });
}

void LevelB::update(float deltaTime)
{
    if (mGameState.nextSceneID != NO_SCENE) return;

    // Pulsating checkpoint
    float checkpointSize = mGameState.checkpoint->getScale().x;

    if (mGameState.checkpointGrowing)
    {
        checkpointSize += 10.0f * deltaTime;

        if (checkpointSize >= TILE_DIMENSION * 1.1f)
        {
            checkpointSize = TILE_DIMENSION * 1.1f;
            mGameState.checkpointGrowing = false;
        }
    }
    else
    {
        checkpointSize -= 10.0f * deltaTime;

        if (checkpointSize <= TILE_DIMENSION * 0.9f)
        {
            checkpointSize = TILE_DIMENSION * 0.9f;
            mGameState.checkpointGrowing = true;
        }
    }

    mGameState.checkpoint->setScale({ checkpointSize, checkpointSize });

    mGameState.pacMan->update(
        deltaTime,      // delta time / fixed timestep
        nullptr,        // player
        mGameState.map // map
    );

    for (int i = 0; i < mGameState.ghostCount; i++)
    {
        mGameState.ghosts[i]->update(
            deltaTime,
            mGameState.pacMan,
            mGameState.map
        );
    }

    for (int i = 0; i < mGameState.ghostCount; i++)
    {
        if (mGameState.pacMan->isTouching(mGameState.ghosts[i]))
        {
            mGameState.lives--;

            if (mGameState.lives == 0) mGameState.nextSceneID = LOSE;
            else
            {
                mGameState.pacMan->setPosition({
                    mOrigin.x - 6.0f * TILE_DIMENSION,
                    mOrigin.y + 6.0f * TILE_DIMENSION
                });

                mGameState.pacMan->moveRight();
                mGameState.pacMan->resetMovement();
            }

            return;
        }
    }

    if (mGameState.pacMan->isTouching(mGameState.checkpoint))
        mGameState.nextSceneID = LEVEL_C;
}

void LevelB::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    mGameState.map->render();
    mGameState.checkpoint->render();

    for (int i = 0; i < mGameState.ghostCount; i++)
    {
        mGameState.ghosts[i]->render();
    }

    mGameState.pacMan->render();

    DrawText("Level 2", 10, 10, 25, WHITE);
    DrawText("Checkpoints: 1/3", 10, 35, 25, WHITE);
    DrawText(TextFormat("Lives: %d", mGameState.lives), 10, 60, 25, WHITE);
}

void LevelB::shutdown()
{
    delete mGameState.pacMan;
    mGameState.pacMan = nullptr;

    for (int i = 0; i < mGameState.ghostCount; i++)
    {
        delete mGameState.ghosts[i];
        mGameState.ghosts[i] = nullptr;
    }

    mGameState.ghostCount = 0;

    delete mGameState.checkpoint;
    mGameState.checkpoint = nullptr;

    delete mGameState.map;
    mGameState.map = nullptr;
}