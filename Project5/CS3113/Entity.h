#ifndef ENTITY_H
#define ENTITY_H

#include "Map.h"

enum Direction    { LEFT, UP, RIGHT, DOWN          }; // For walking
enum EntityStatus { ACTIVE, INACTIVE               };
enum EntityType   { PLAYER, BLOCK, NPC, EMPTY      };
enum AIType       { WANDERER, FOLLOWER, TELEPORTER };
enum AIState      { WALKING, IDLE                  };

class Entity
{
private:
    Vector2 mPosition;
    Vector2 mMovement;
    Vector2 mVelocity;

    Vector2 mScale;
    Vector2 mColliderDimensions;

    Texture2D   mTexture;
    Texture2D   mSecondTexture;
    bool        mHasSecondTexture = false;

    Direction mDirection;
    Direction mDirectionFaced = RIGHT;
    int       mFrameSpeed;

    int   mCurrentFrameIndex = 0;
    float mAnimationTime     = 0.0f;

    int   mSpeed;
    float mAngle;

    bool mIsCollidingTop    = false;
    bool mIsCollidingBottom = false;
    bool mIsCollidingRight  = false;
    bool mIsCollidingLeft   = false;

    EntityStatus mEntityStatus = ACTIVE;
    EntityType   mEntityType;

    AIType  mAIType;
    AIState mAIState;
    Vector2 mTeleportPosition;

    bool isColliding(Entity *other) const;

    void checkCollisionY(Map *map);

    void checkCollisionX(Map *map);

    void resetColliderFlags()
    {
        mIsCollidingTop    = false;
        mIsCollidingBottom = false;
        mIsCollidingRight  = false;
        mIsCollidingLeft   = false;
    }

    void animate(float deltaTime);
    void AIActivate(Entity *target);
    void AIWander();
    void AIFollow(Entity *target);
    void AITeleport();

public:
    static constexpr int   DEFAULT_SIZE          = 250;
    static constexpr int   DEFAULT_SPEED         = 200;

    Entity();
    Entity(
        Vector2     position,
        Vector2     scale,
        const char *textureFilepath,
        EntityType  entityType
    );
    ~Entity();

    void update(
        float   deltaTime,
        Entity *player,
        Map    *map
    );
    void render();
    void normaliseMovement() { Normalise(&mMovement); }

    bool isActive() { return mEntityStatus == ACTIVE; }
    bool isTouching(Entity *other) const { return isColliding(other); }

    void moveUp()    { mMovement.y = -1; mDirection = UP;    }
    void moveDown()  { mMovement.y =  1; mDirection = DOWN;  }
    void moveLeft()  { mMovement.x = -1; mDirection = LEFT; mDirectionFaced = LEFT;  }
    void moveRight() { mMovement.x =  1; mDirection = RIGHT; mDirectionFaced = RIGHT; }

    void resetMovement() { mMovement = { 0.0f, 0.0f }; }

    Vector2     getPosition()              const { return mPosition;              }
    Vector2     getMovement()              const { return mMovement;              }
    Vector2     getVelocity()              const { return mVelocity;              }
    Vector2     getScale()                 const { return mScale;                 }
    Vector2     getColliderDimensions()    const { return mColliderDimensions;    }

    void setPosition(Vector2 newPosition)
        { mPosition = newPosition;                 }
    void setScale(Vector2 newScale)
        { mScale = newScale;                       }
    void setSecondTexture(const char *textureFilepath)
    {
        mSecondTexture = LoadTexture(textureFilepath);
        mHasSecondTexture = true;
    }
    void setColliderDimensions(Vector2 newDimensions)
        { mColliderDimensions = newDimensions;     }
    void setSpeed(int newSpeed)
        { mSpeed = newSpeed;                       }
    void setFrameSpeed(int newSpeed)
        { mFrameSpeed = newSpeed;                  }
    void setAIState(AIState newState)
        { mAIState = newState;                     }
    void setAIType(AIType newType)
        { mAIType = newType;                       }
    void setTeleportPosition(Vector2 newPosition)
        { mTeleportPosition = newPosition;         }
};

#endif // ENTITY_H