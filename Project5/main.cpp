/**
 * Author: Kenneth Sun
 * Assignment: Pac-Man
 * Date due: 12/07/2026, 2:00pm
 * I pledge that I have completed this assignment without
 * collaborating with anyone else, in conformance with the
 * NYU School of Engineering Policies and Procedures on
 * Academic Misconduct.
 **/

#include "CS3113/ShaderProgram.h"

// Global Constants
constexpr int SCREEN_WIDTH  = 1000,
              SCREEN_HEIGHT = 600,
              FPS           = 120;

constexpr Vector2 ORIGIN = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };

constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;

// Global Variables
AppStatus gAppStatus   = RUNNING;
float gPreviousTicks   = 0.0f,
      gTimeAccumulator = 0.0f;

int gLives = 3;

Scene                     *gCurrentScene = nullptr;
std::map<SceneID, Scene *> gLevels       = {};

Menu *gMenu;
LevelA *gLevelA;
LevelB *gLevelB;
LevelC *gLevelC;
Win *gWin;
Lose *gLose;

Camera2D gCamera = { 0 };
ShaderProgram gShader;
Vector2 gLightPosition = { 0.0f, 0.0f };

Music gBackgroundMusic;
Sound gGameStartSound;
Sound gCrashSound;
Sound gCheckpointSound;
Sound gCheeringSound;
Sound gFailSound;

// Function Declarations
void switchToScene(Scene *scene);
void initialise();
void processInput();
void update();
void render();
void shutdown();

void switchToScene(Scene *scene)
{
    if (gCurrentScene)
    {
        gLives = gCurrentScene->getLives();
        gCurrentScene->shutdown();
    }

    if (scene == gLevels[MENU])
    {
        gLives = 3;
        PlayMusicStream(gBackgroundMusic);
    }

    if (scene == gLevels[WIN] || scene == gLevels[LOSE]) StopMusicStream(gBackgroundMusic);

    gCurrentScene = scene;
    gCurrentScene->setLives(gLives);
    gCurrentScene->initialise();
    gCamera.target = ORIGIN;
}

void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Pac-Man");
    InitAudioDevice();

    gBackgroundMusic = LoadMusicStream("assets/game/SilentPartnerWhistlingDownTheRoad.mp3");
    gBackgroundMusic.looping = true;
    SetMusicVolume(gBackgroundMusic, 0.5f);

    gGameStartSound = LoadSound("assets/game/GameStart.mp3");
    gCrashSound = LoadSound("assets/game/Crash.mp3");
    gCheckpointSound = LoadSound("assets/game/Checkpoint.mp3");
    gCheeringSound = LoadSound("assets/game/CrowdCheerAndApplause.mp3");
    gFailSound = LoadSound("assets/game/Fail.mp3");

    gShader.load("shaders/vertex.glsl", "shaders/fragment.glsl");

    gMenu   = new Menu(ORIGIN, "#005000");
    gLevelA = new LevelA(ORIGIN, "#005000");
    gLevelB = new LevelB(ORIGIN, "#005000");
    gLevelC = new LevelC(ORIGIN, "#005000");
    gWin    = new Win(ORIGIN, "#005000");
    gLose   = new Lose(ORIGIN, "#005000");

    gLevels[MENU]    = gMenu;
    gLevels[LEVEL_A] = gLevelA;
    gLevels[LEVEL_B] = gLevelB;
    gLevels[LEVEL_C] = gLevelC;
    gLevels[WIN]     = gWin;
    gLevels[LOSE]    = gLose;

    switchToScene(gLevels[MENU]);

    gCamera.offset   = ORIGIN;
    gCamera.rotation = 0.0f;
    gCamera.zoom     = 1.0f;

    SetTargetFPS(FPS);
}

void processInput()
{
    if (gCurrentScene->getState().pacMan != nullptr)
    {
        gCurrentScene->getState().pacMan->resetMovement();

        if      (IsKeyDown(KEY_A)) gCurrentScene->getState().pacMan->moveLeft();
        else if (IsKeyDown(KEY_D)) gCurrentScene->getState().pacMan->moveRight();

        if      (IsKeyDown(KEY_W)) gCurrentScene->getState().pacMan->moveUp();
        else if (IsKeyDown(KEY_S)) gCurrentScene->getState().pacMan->moveDown();

        if (GetLength(gCurrentScene->getState().pacMan->getMovement()) > 1.0f)
            gCurrentScene->getState().pacMan->normaliseMovement();
    }

    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) gAppStatus = TERMINATED;
}

void update()
{
    if (gCurrentScene != gLevels[WIN] && gCurrentScene != gLevels[LOSE])
        UpdateMusicStream(gBackgroundMusic);

    float ticks = (float) GetTime();
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks  = ticks;

    deltaTime += gTimeAccumulator;

    if (deltaTime < FIXED_TIMESTEP)
    {
        gTimeAccumulator = deltaTime;
        return;
    }

    while (deltaTime >= FIXED_TIMESTEP)
    {
        int previousLives = gCurrentScene->getLives();

        gCurrentScene->update(FIXED_TIMESTEP);

        if (gCurrentScene->getLives() < previousLives && gCurrentScene->getLives() > 0)
            PlaySound(gCrashSound);

        deltaTime -= FIXED_TIMESTEP;
    }
    gTimeAccumulator = deltaTime;
}

void render()
{
    BeginDrawing();
    BeginMode2D(gCamera);

    if (gCurrentScene->getState().pacMan != nullptr)
    {
        if (GetLength(gCurrentScene->getState().pacMan->getVelocity()) != 0)
            gLightPosition = gCurrentScene->getState().pacMan->getPosition();
        else
            gLightPosition = { 0.0f, 0.0f }; // Disable lighting

        gShader.begin();

        gShader.setVector2("lightPosition", gLightPosition);
        gCurrentScene->render();

        gShader.end();
    }
    else
    {
        gCurrentScene->render();
    }

    EndMode2D();
    EndDrawing();
}

void shutdown()
{
    if (gCurrentScene) gCurrentScene->shutdown();

    delete gMenu;
    delete gLevelA;
    delete gLevelB;
    delete gLevelC;
    delete gWin;
    delete gLose;

    gLevels.clear();

    gShader.unload();

    UnloadMusicStream(gBackgroundMusic);
    UnloadSound(gGameStartSound);
    UnloadSound(gCrashSound);
    UnloadSound(gCheckpointSound);
    UnloadSound(gCheeringSound);
    UnloadSound(gFailSound);
    CloseAudioDevice();
    CloseWindow();
}

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();

        if (gCurrentScene->getState().nextSceneID != NO_SCENE)
        {
            SceneID sceneID = gCurrentScene->getState().nextSceneID;

            if (sceneID == LEVEL_A) PlaySound(gGameStartSound);
            else if (sceneID == LEVEL_B || sceneID == LEVEL_C) PlaySound(gCheckpointSound);
            else if (sceneID == WIN) PlaySound(gCheeringSound);
            else if (sceneID == LOSE) PlaySound(gFailSound);

            switchToScene(gLevels[sceneID]);
        }

        render();
    }

    shutdown();

    return 0;
}