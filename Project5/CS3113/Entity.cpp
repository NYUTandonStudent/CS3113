#include "Entity.h"

Entity::Entity()
    : mPosition{ 0.0f, 0.0f }, mMovement{ 0.0f, 0.0f },
      mVelocity{ 0.0f, 0.0f },
      mScale{ DEFAULT_SIZE, DEFAULT_SIZE },
      mColliderDimensions{ DEFAULT_SIZE, DEFAULT_SIZE },
      mTexture{}, mAngle{ 0.0f },
      mDirection{ RIGHT }, mFrameSpeed{ 0 },
      mEntityType{ EMPTY }
{}

Entity::Entity(
    Vector2     position,
    Vector2     scale,
    const char *textureFilepath,
    EntityType  entityType
)
    : mPosition{ position }, mVelocity{ 0.0f, 0.0f },
      mScale{ scale }, mMovement{ 0.0f, 0.0f },
      mColliderDimensions{ scale }, mTexture{ LoadTexture(textureFilepath) },
      mDirection{ RIGHT },
      mFrameSpeed{ 0 }, mSpeed{ DEFAULT_SPEED },
      mAngle{ 0.0f }, mEntityType{ entityType }
{}

Entity::~Entity()
{
    UnloadTexture(mTexture);
    if (mHasSecondTexture) UnloadTexture(mSecondTexture);
}

void Entity::checkCollisionY(Map *map)
{
    if (map == nullptr) return;

    Vector2 topCentreProbe = { mPosition.x,
                               mPosition.y - (mColliderDimensions.y / 2.0f) };
    Vector2 topLeftProbe   = { mPosition.x - (mColliderDimensions.x / 2.0f),
                               mPosition.y - (mColliderDimensions.y / 2.0f) };
    Vector2 topRightProbe  = { mPosition.x + (mColliderDimensions.x / 2.0f),
                               mPosition.y - (mColliderDimensions.y / 2.0f) };

    Vector2 bottomCentreProbe = {
        mPosition.x, mPosition.y + (mColliderDimensions.y / 2.0f)
    };
    Vector2 bottomLeftProbe  = { mPosition.x - (mColliderDimensions.x / 2.0f),
                                 mPosition.y + (mColliderDimensions.y / 2.0f) };
    Vector2 bottomRightProbe = { mPosition.x + (mColliderDimensions.x / 2.0f),
                                 mPosition.y + (mColliderDimensions.y / 2.0f) };

    float xOverlap = 0.0f;
    float yOverlap = 0.0f;

    // COLLISION ABOVE (moving upward)
    if (((map->isSolidTileAt(topCentreProbe, &xOverlap, &yOverlap) &&
          xOverlap >= 0.5f) ||
         (map->isSolidTileAt(topLeftProbe, &xOverlap, &yOverlap) &&
          xOverlap >= 0.5f) ||
         (map->isSolidTileAt(topRightProbe, &xOverlap, &yOverlap) &&
          xOverlap >= 0.5f)) &&
        mVelocity.y < 0.0f)
    {
        mPosition.y     += yOverlap; // push down
        mVelocity.y      = 0.0f;
        mIsCollidingTop  = true;
    }

    // COLLISION BELOW (moving downward)
    if (((map->isSolidTileAt(bottomCentreProbe, &xOverlap, &yOverlap) &&
          xOverlap >= 0.5f) ||
         (map->isSolidTileAt(bottomLeftProbe, &xOverlap, &yOverlap) &&
          xOverlap >= 0.5f) ||
         (map->isSolidTileAt(bottomRightProbe, &xOverlap, &yOverlap) &&
          xOverlap >= 0.5f)) &&
        mVelocity.y > 0.0f)
    {
        mPosition.y        -= yOverlap; // push up
        mVelocity.y         = 0.0f;
        mIsCollidingBottom  = true;
    }
}

void Entity::checkCollisionX(Map *map)
{
    if (map == nullptr) return;

    Vector2 leftCentreProbe  = { mPosition.x - (mColliderDimensions.x / 2.0f),
                                 mPosition.y };
    Vector2 leftTopProbe     = { mPosition.x - (mColliderDimensions.x / 2.0f),
                                 mPosition.y - (mColliderDimensions.y / 2.0f) };
    Vector2 leftBottomProbe  = { mPosition.x - (mColliderDimensions.x / 2.0f),
                                 mPosition.y + (mColliderDimensions.y / 2.0f) };

    Vector2 rightCentreProbe = { mPosition.x + (mColliderDimensions.x / 2.0f),
                                 mPosition.y };
    Vector2 rightTopProbe    = { mPosition.x + (mColliderDimensions.x / 2.0f),
                                 mPosition.y - (mColliderDimensions.y / 2.0f) };
    Vector2 rightBottomProbe = { mPosition.x + (mColliderDimensions.x / 2.0f),
                                 mPosition.y + (mColliderDimensions.y / 2.0f) };

    float xOverlap = 0.0f;
    float yOverlap = 0.0f;

    // COLLISION ON RIGHT (moving right)
    if (((map->isSolidTileAt(rightCentreProbe, &xOverlap, &yOverlap) &&
          yOverlap >= 0.5f) ||
         (map->isSolidTileAt(rightTopProbe, &xOverlap, &yOverlap) &&
          yOverlap >= 0.5f) ||
         (map->isSolidTileAt(rightBottomProbe, &xOverlap, &yOverlap) &&
          yOverlap >= 0.5f)) &&
        mVelocity.x > 0.0f)
    {
        mPosition.x       -= xOverlap * 1.01f; // push left
        mVelocity.x        = 0.0f;
        mIsCollidingRight  = true;
    }

    // COLLISION ON LEFT (moving left)
    if (((map->isSolidTileAt(leftCentreProbe, &xOverlap, &yOverlap) &&
          yOverlap >= 0.5f) ||
         (map->isSolidTileAt(leftTopProbe, &xOverlap, &yOverlap) &&
          yOverlap >= 0.5f) ||
         (map->isSolidTileAt(leftBottomProbe, &xOverlap, &yOverlap) &&
          yOverlap >= 0.5f)) &&
        mVelocity.x < 0.0f)
    {
        mPosition.x      += xOverlap * 1.01f; // push right
        mVelocity.x       = 0.0f;
        mIsCollidingLeft  = true;
    }
}

bool Entity::isColliding(Entity *other) const
{
    if (!other->isActive() || other == this) return false;

    float xDistance =
        fabs(mPosition.x - other->getPosition().x) -
        ((mColliderDimensions.x + other->getColliderDimensions().x) / 2.0f);
    float yDistance =
        fabs(mPosition.y - other->getPosition().y) -
        ((mColliderDimensions.y + other->getColliderDimensions().y) / 2.0f);

    return xDistance < 0.0f && yDistance < 0.0f;
}

void Entity::animate(float deltaTime)
{
    mAnimationTime        += deltaTime;
    float secondsPerFrame  = 1.0f / mFrameSpeed;

    if (mAnimationTime >= secondsPerFrame)
    {
        mAnimationTime = 0.0f;

        mCurrentFrameIndex++;
        mCurrentFrameIndex %= 2;
    }
}

void Entity::AIWander()
{
    if (mIsCollidingLeft) moveRight();
    else if (mIsCollidingRight) moveLeft();
    else if (mDirection == LEFT) moveLeft();
    else moveRight();
}

void Entity::AITeleport()
{
    if (mIsCollidingRight) mPosition = mTeleportPosition;
    moveRight();
}

void Entity::AIFollow(Entity *target)
{
    resetMovement();

    switch (mAIState)
    {
    case IDLE:
        if (Vector2Distance(mPosition, target->getPosition()) <= 150.0f)
            mAIState = WALKING;
        break;

    case WALKING:
        if (Vector2Distance(mPosition, target->getPosition()) > 150.0f)
        {
            mAIState = IDLE;
            break;
        }

        if (mPosition.x > target->getPosition().x) moveLeft();
        else if (mPosition.x < target->getPosition().x) moveRight();

        if (mPosition.y > target->getPosition().y) moveUp();
        else if (mPosition.y < target->getPosition().y) moveDown();

        if (GetLength(mMovement) > 1.0f) normaliseMovement();
        break;

    default:
        break;
    }
}

void Entity::AIActivate(Entity *target)
{
    switch (mAIType)
    {
    case WANDERER:
        AIWander();
        break;

    case FOLLOWER:
        AIFollow(target);
        break;

    case TELEPORTER:
        AITeleport();
        break;

    default:
        break;
    }
}

void Entity::update(
    float   deltaTime,
    Entity *player,
    Map    *map
)
{
    if (mEntityStatus == INACTIVE) return;

    if (mEntityType == NPC) AIActivate(player);

    resetColliderFlags();

    mVelocity.x = mMovement.x * mSpeed;
    mVelocity.y = mMovement.y * mSpeed;

    mPosition.y += mVelocity.y * deltaTime;
    checkCollisionY(map);

    mPosition.x += mVelocity.x * deltaTime;
    checkCollisionX(map);

    if (mHasSecondTexture && GetLength(mVelocity) != 0) animate(deltaTime);
}

void Entity::render()
{
    if (mEntityStatus == INACTIVE) return;

    Texture2D currentTexture = mTexture;

    if (mHasSecondTexture && mCurrentFrameIndex == 1) currentTexture = mSecondTexture;

    Rectangle textureArea = { // top-left corner
                              0.0f,
                              0.0f,

                              // texture dimensions
                              static_cast<float>(currentTexture.width),
                              static_cast<float>(currentTexture.height)
    };

    if (mEntityType == PLAYER && mDirectionFaced == LEFT)
        textureArea.width *= -1; // Flip horizontally

    Rectangle destinationArea = { mPosition.x,
                                  mPosition.y,
                                  static_cast<float>(mScale.x),
                                  static_cast<float>(mScale.y) };

    Vector2 originOffset = { static_cast<float>(mScale.x) / 2.0f,
                             static_cast<float>(mScale.y) / 2.0f };

    DrawTexturePro(
        currentTexture, textureArea, destinationArea, originOffset, mAngle, WHITE
    );
}