#include "DungeonL1.h"

DungeonL1::DungeonL1()                                      : Scene { {0.0f}, nullptr   } {}
DungeonL1::DungeonL1(Vector2 origin, const char *bgHexCode) : Scene { origin, bgHexCode } {}

DungeonL1::~DungeonL1() { shutdown(); }
Texture classroom;

void DungeonL1::initialise()
{
   mGameState.nextSceneID = NO_SCENE;

   mGameState.bgm = LoadMusicStream("assets/Level Up.mp3");
   SetMusicVolume(mGameState.bgm, 0.33f);
   PlayMusicStream(mGameState.bgm);

   classroom = LoadTexture("assets/empty classroom.png");
   mClassroomRatio = (float)classroom.height / (float)classroom.width;
   mSheHasKey = false;
   mDoorHasBeenFound = false;
   mDoorHasBeenOpened = false;
   mTimeOfThisScene = 0;
   std::map<Animation, std::vector<int>> hinakoAnimationAtlas = 
   {
      {IDLE_DOWN,  { 0,   1 }},
      {WALK_DOWN,  { 2,   3 }},
      {IDLE_UP,    { 4,   5 }},
      {WALK_UP,    { 6,   7 }},
      {IDLE_LEFT,  { 8,   9 }},
      {WALK_LEFT,  { 10, 11 }},
      {IDLE_RIGHT, { 12, 13 }},
      {WALK_RIGHT, { 14, 15 }},

      {ATK_D, {8, 9}},
      {ATK_U, {10, 11}},
      {ATK_L, {12, 12}},
      {ATK_R, {14, 15}}
   };
   std::map<Animation, std::vector<int>> doorAnimationAtlas = 
   {
      {OPEN,  {1, 3, 2, 0}},
      {CLOSE, {0, 2, 3, 1}}
   };
   
   std::map<Animation, std::string> hinakoTextures = 
   {
      {IDLE_DOWN,  "assets/girl.png"},
      {WALK_DOWN,  "assets/girl.png"},
      {IDLE_UP,    "assets/girl.png"},
      {WALK_UP,    "assets/girl.png"},
      {IDLE_LEFT,  "assets/girl.png"},
      {WALK_LEFT,  "assets/girl.png"},
      {IDLE_RIGHT, "assets/girl.png"},
      {WALK_RIGHT, "assets/girl.png"},

      {ATK_D, "assets/axegirl.png"},
      {ATK_U, "assets/axegirl.png"},
      {ATK_L, "assets/axegirl.png"},
      {ATK_R, "assets/axegirl.png"}
   };
   std::map<Animation, std::string> doorTextures = 
   {
      {OPEN,   "assets/door.png"},
      {CLOSE,  "assets/door.png"},
   };
   std::map<Animation, Vector2> hinakoSpritesheetDimensions = 
   { 
      {IDLE_DOWN,  {4, 4}},
      {WALK_DOWN,  {4, 4}},
      {IDLE_UP,    {4, 4}},
      {WALK_UP,    {4, 4}},
      {IDLE_LEFT,  {4, 4}},
      {WALK_LEFT,  {4, 4}},
      {IDLE_RIGHT, {4, 4}},
      {WALK_RIGHT, {4, 4}},

      {ATK_U, {12, 2}},
      {ATK_D, {12, 2}},
      {ATK_L, {12, 2}},
      {ATK_R, {12, 2}},
   };
   std::map<Animation, Vector2> doorSpritesheetDimensions = 
   { 
      {OPEN,   {4, 1}},
      {CLOSE,  {4, 1}},
   };
   mGameState.door = new Entity{
      {500, 836},
      {100, 100},
      doorTextures,
      ATLAS,
      doorSpritesheetDimensions,
      doorAnimationAtlas,
      DOOR
   };
   float sizeRatio  = 48.0f / 64.0f;
   mGameState.hinako = new Entity(
      {500, 308},
      {150.0f * sizeRatio, 150.0f},
      hinakoTextures,
      ATLAS,
      hinakoSpritesheetDimensions,
      hinakoAnimationAtlas,
      PLAYER
   );
   mGameState.key = new Entity(
      {-9999, -9999},
      {50, 50},
      "assets/key.png",
      KEY
   );
   //mGameState.key = new Entity(
   //   {}
   //)
   mGameState.hinako->setColliderDimensions({
      mGameState.hinako->getScale().x / 1.5f,
      mGameState.hinako->getScale().y / 1.5f
   });
   mGameState.hinako->setFrameSpeed(Entity::DEFAULT_FRAME_SPEED / 4);
}

void DungeonL1::update(float deltaTime)
{
   UpdateMusicStream(mGameState.bgm);
   mTimeOfThisScene++;
   float mLines[4][2][2] = {
      {{0, 0}, {0, 1000 * mClassroomRatio}},
      {{1000, 0}, {1000, mClassroomRatio}},
      {{0, 1000 * mClassroomRatio}, {1000, 1000 * mClassroomRatio}},
      {{0, 0}, {1000, 0}}
   };

   float herX = mGameState.hinako->getPosition().x;
   float herY = mGameState.hinako->getPosition().y;
   float herMaxY = mClassroomRatio * 1000;
   float keyX = mGameState.key->getPosition().x;
   float keyY = mGameState.key->getPosition().y;



   //scene
   if (fabs(herX - keyX) < 50 && fabs(herY - keyY) < 50) {
      mSheHasKey = true;
   }
   if (herY >= 700 && herX < 529 && herX > 469 && mSheHasKey && !mDoorHasBeenOpened) {
      mDoorHasBeenOpened = true;
      mTimeDoorOpens = mTimeOfThisScene;
   }
   if (!mDoorHasBeenFound && herY >= 700 && herX < 529 && herX > 469) {
      mDoorHasBeenFound = true;
   }
   if (herY >= 700 && herX < 529 && herX > 469) {
      mTimeSheFoundDoor = mTimeOfThisScene;
   }
   if (herY >= 800) {
      mGameState.nextSceneID = L2;
   }

   //hinako
   if (!(mDoorHasBeenOpened && mTimeOfThisScene > mTimeDoorOpens + 100)) {
      if (herX < 90)       {mGameState.hinako->setX(90);    return;}
      if (herX > 909)    {mGameState.hinako->setX(909); return;}
      if (herY < 212)       {mGameState.hinako->setY(212);    return;}
      if (herY > 742) {mGameState.hinako->setY(742);    return;}
   }
   mGameState.hinako->resetSpeech();
   if (mTimeOfThisScene < 360) {
      mGameState.hinako->speak("I want to leave here...");
   }
   if (!mSheHasKey && mDoorHasBeenFound && mTimeOfThisScene < mTimeSheFoundDoor + 240) {
      mGameState.hinako->speak("The door is locked...");
   }
   if (mDoorHasBeenOpened && mTimeOfThisScene > mTimeDoorOpens + 100) {
      if (herX < 480 ) {
         mGameState.hinako->moveRight();
      } else if (herX > 520) {
         mGameState.hinako->moveLeft();
      } else if (herY < 800) {
         mGameState.hinako->moveDown();
      }
   }
   mGameState.hinako->update(
      deltaTime,      // delta time / fixed timestep
      nullptr,        // player
      nullptr,       // map
      nullptr,
      0                 
   );

   //key
   if (mTimeSheFoundDoor > 0) {
      mGameState.key->setPosition({116, 285});
   }
   if (mSheHasKey) {
      mGameState.key->setPosition({-9999, -9999});
   }

   //door
   if (mDoorHasBeenOpened && mTimeOfThisScene < mTimeDoorOpens + 100) {
      mGameState.door->update(deltaTime, nullptr, nullptr, nullptr, 0);
   }
}
void DungeonL1::render()
{

   float herX = mGameState.hinako->getPosition().x;
   float herY = mGameState.hinako->getPosition().y;

   ClearBackground(BLACK);
   DrawTexturePro(
      classroom,
      {
         0,
         0,
         (float)classroom.width,
         (float)classroom.height
      },
      {0, 0, 1000, (float)classroom.height / (float)classroom.width * 1000},
      {0, 0},
      0,
      WHITE
   );

   mGameState.door->render();
   mGameState.key->render();
   mGameState.hinako->render();
}

void DungeonL1::shutdown()
{
   delete mGameState.hinako;
   delete mGameState.door;
   UnloadMusicStream(mGameState.bgm);
   UnloadTexture(classroom);

}
bool DungeonL1::resolveLines()
{
   for (int i = 0; i < 4; i++);
   return false;
}