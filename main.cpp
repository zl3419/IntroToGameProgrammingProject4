#include "CS3113/ShaderProgram.h"
#include "CS3113/Start.h"
#include "CS3113/DungeonL1.h"
#include "CS3113/DungeonL2.h"
#include "CS3113/DungeonL3.h"
#include "CS3113/Win.h"
#include "CS3113/Lose.h"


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

Scene                     *gCurrentScene = nullptr;
std::map<SceneID, Scene *> gLevels       = {};

Camera2D gCamera = { 0 };

Effects *gEffects = nullptr;

ShaderProgram gShader;
Vector2 gLightPosition = { 0.0f, 0.0f };
Vector2 gCharging = {0.0f, 0.0f};

int gLives = 3;
Sound gJumpSound;
Sound gDeathSound;
// Function Declarations
void switchToScene(Scene *scene);
void initialise();
void processInput();
void update();
void render();
void shutdown();

void switchToScene(Scene *scene)
{
    if (gCurrentScene) gCurrentScene->shutdown();
    gCurrentScene = scene;
    gCurrentScene->initialise();
    gCamera.target = gCurrentScene->getState().hinako->getPosition();
}

void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "ESCAPE THE ISLAND");
    InitAudioDevice();

    gShader.load("shaders/vertex.glsl", "shaders/fragment.glsl");

    gJumpSound = LoadSound("assets/jump.mp3");
    gDeathSound = LoadSound("assets/death.mp3");
    gLevels[DUNGEON] = new Dungeon(ORIGIN, "#011627");

    gLevels[START] = new Start(ORIGIN, "#011627");
    gLevels[L1] = new DungeonL1(ORIGIN, "#011627");
    gLevels[L2] = new DungeonL2(ORIGIN, "#011627");
    gLevels[L3] = new DungeonL3(ORIGIN, "#011627");
    gLevels[ENDWIN] = new Win(ORIGIN, "#011627");
    gLevels[ENDLOSE] = new Lose(ORIGIN, "#011627");

    switchToScene(gLevels[START]);

    gCamera.offset   = ORIGIN;
    gCamera.rotation = 0.0f;
    gCamera.zoom     = 1.0f;

    gEffects = new Effects(ORIGIN, (float) SCREEN_WIDTH * 1.25f, (float) SCREEN_HEIGHT * 1.25f);

    gEffects->start(FADEIN);
    gEffects->setEffectSpeed(0.33f);

    SetTargetFPS(FPS);
}

void processInput() 
{
    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) gAppStatus = TERMINATED;
    
    if (IsKeyPressed(KEY_ONE)) switchToScene(gLevels[L1]);
    if (IsKeyPressed(KEY_TWO)) switchToScene(gLevels[L2]);
    if (IsKeyPressed(KEY_THREE)) switchToScene(gLevels[L3]);

    if (IsKeyPressed(KEY_ENTER))  {
        gCurrentScene->processEnter();
        return;
    }
    gCurrentScene->getState().hinako->resetMovement();

    if      (IsKeyDown(KEY_A)) gCurrentScene->getState().hinako->moveLeft();
    else if (IsKeyDown(KEY_D)) gCurrentScene->getState().hinako->moveRight();

    if      (IsKeyDown(KEY_W)){
        gCurrentScene->getState().hinako->jump();
        PlaySound(gJumpSound);
    } 
    if (GetLength(gCurrentScene->getState().hinako->getMovement()) > 1.0f) 
        gCurrentScene->getState().hinako->normaliseMovement();

    Animation hinakosCurrAnim = gCurrentScene->getState().hinako->getAnimation();

    if ((IsKeyDown(KEY_S) && hinakosCurrAnim != CHARGING) || IsKeyReleased(KEY_S)) {
        gCurrentScene->getState().hinako->charge();
    }
}

void update() 
{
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
        gCurrentScene->update(FIXED_TIMESTEP);

        Vector2 cameraTarget = { gCurrentScene->getState().hinako->getPosition().x, ORIGIN.y };

        //if (gCurrentScene->getState().hinako->getPosition().x > gCurrentScene->getState().map->getLeftBoundary()  + (GetScreenWidth() / 2) &&
        //    gCurrentScene->getState().hinako->getPosition().x < gCurrentScene->getState().map->getRightBoundary() - (GetScreenWidth() / 2))
        panCamera(&gCamera, &cameraTarget);

        gEffects->update(FIXED_TIMESTEP, &cameraTarget);

        gLightPosition = gCurrentScene->getState().hinako->getPosition();
        if (gCurrentScene->getState().hinako->isCollidingEnemy()) {
            gLives--;
            PlaySound(gDeathSound);
            switchToScene(gLevels[L1]);
        }    
        if (gLives <= 0) {
            gLives = 3;
            switchToScene(gLevels[ENDLOSE]);
        }
        deltaTime -= FIXED_TIMESTEP;
    }
}

void render()
{
    BeginDrawing();
    BeginMode2D(gCamera);
    gShader.begin();

    gCurrentScene->render();
    gShader.setVector2("lightPosition", gLightPosition);
    if (gCurrentScene->getState().hinako->getAnimation() == CHARGING)
        gShader.setInt("charging", 1);
    else 
        gShader.setInt("charging", 0);
    gShader.end();
    gEffects->render();



    EndMode2D();
    std::string livesText = "LIVES: " + std::to_string(gLives);


    DrawText(livesText.c_str(), 20, 20, 40, GREEN);
    //gCurrentScene->getState().hinako->displayCollider();

    EndDrawing();
}

void shutdown()
{
    for (std::pair<const SceneID, Scene *> &entry : gLevels)
        delete entry.second;
    gLevels.clear();

    delete gEffects;
    gEffects = nullptr;

    gShader.unload();
    UnloadSound(gJumpSound);
    UnloadSound(gDeathSound);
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
            SceneID id = gCurrentScene->getState().nextSceneID;
            //if (id == START) gLives = 3;
            switchToScene(gLevels[id]);
            
        }

        render();
    }

    shutdown();

    return 0;
}