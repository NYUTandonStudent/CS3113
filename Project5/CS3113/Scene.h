#ifndef SCENE_H
#define SCENE_H

#include "Entity.h"

struct GameState
{
    Entity *pacMan;
    Entity *ghosts[12];
    int ghostCount;
    Entity *checkpoint;
    Map *map;
    int lives;
    bool checkpointGrowing = true;

    SceneID nextSceneID;
};

class Scene
{
protected:
    GameState   mGameState;
    Vector2     mOrigin;
    const char *mBGColourHexCode = "#005000";

public:
    Scene();
    Scene(Vector2 origin, const char *bgHexCode);

    virtual void initialise() = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;
    virtual void shutdown() = 0;

    GameState   getState()           const { return mGameState;       }
    Vector2     getOrigin()          const { return mOrigin;          }
    const char *getBGColourHexCode() const { return mBGColourHexCode; }

    int getLives() const { return mGameState.lives; }
    void setLives(int newLives) { mGameState.lives = newLives; }
};

#endif // SCENE_H