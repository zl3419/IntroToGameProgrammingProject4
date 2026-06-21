#include "DungeonL3.h"

DungeonL3::DungeonL3()                                      : Scene { {0.0f}, nullptr   } {}
DungeonL3::DungeonL3(Vector2 origin, const char *bgHexCode) : Scene { origin, bgHexCode } {}

DungeonL3::~DungeonL3() { shutdown(); }

void DungeonL3::initialise()
{
   mGameState.nextSceneID = NO_SCENE;

   mGameState.bgm = LoadMusicStream("assets/That Zen Moment.mp3");
   mGameState.winSound =  LoadSound("assets/win.mp3");

   SetMusicVolume(mGameState.bgm, 0.33f);
   PlayMusicStream(mGameState.bgm);

   /*
      ----------- MAP -----------
   */
   mGameState.map = new Map(
      16, 8,
      (unsigned int *) mLevelData,
      "assets/game/tiles.png",
      TILE_DIMENSION,
      4, 1,
      mOrigin
   );

   /*
      ----------- PROTAGONIST -----------
   */
   std::map<Animation, std::vector<int>> hinakoAnimationAtlas = 
   {
      {WALK_LEFT,  { 10,11,12 }},
      {WALK_RIGHT, { 4, 5, 6}},
      {IDLE_LEFT,  { 10 }      },
      {IDLE_RIGHT, { 4 }      },
      {CHARGING,   { 1, 2, 3, 4, 5}          }
   };
   std::map<Animation, std::vector<int>> bad = 
   {
      {WALK_LEFT,  { 10,11,12 }},
      {WALK_RIGHT, { 4, 5, 6}},
      {IDLE_LEFT,  { 10 }      },
      {IDLE_RIGHT, { 4 }      },
      {CHARGING,   { 1, 2, 3}          }
   };

   std::map<Animation, std::string> hinakoTextures = 
   {
      {WALK_LEFT,  "assets/healer_m.png"  },
      {WALK_RIGHT, "assets/healer_m.png" },
      {IDLE_LEFT,  "assets/healer_m.png" },
      {IDLE_RIGHT, "assets/healer_m.png"},
      {CHARGING,   "assets/healer_m.png"    },
   };
   std::map<Animation, std::string> badTextures = 
   {
      {WALK_LEFT,  "assets/bad.png"  },
      {WALK_RIGHT, "assets/bad.png" },
      {IDLE_LEFT,  "assets/bad.png" },
      {IDLE_RIGHT, "assets/bad.png"},
      {CHARGING,   "assets/bad.png"    }
   };

   std::map<Animation, Vector2> hinakoSpritesheetDimensions = 
   {
      {WALK_LEFT,  { 4, 3 }},
      {WALK_RIGHT, { 4, 3 }},
      {IDLE_LEFT,  { 4, 3 }},
      {IDLE_RIGHT, { 4, 3 }},
      {CHARGING,   { 4, 3 }}
   };
   std::map<Animation, Vector2> badDimensions = 
   {
      {WALK_LEFT,  { 4,8 }},
      {WALK_RIGHT, { 4, 8 }},
      {IDLE_LEFT,  { 4, 8 }},
      {IDLE_RIGHT, { 4, 8 }},
      {CHARGING,   { 4, 8 }}
   };

   float sizeRatio  = 48.0f / 64.0f;

   // Assets from @see https://sscary.itch.io/the-adventurer-female
   mGameState.hinako = new Entity(
      {mOrigin.x - 200, mOrigin.y - 200.0f},
      {150.0f * sizeRatio, 150.0f},
      hinakoTextures,
      ATLAS,
      hinakoSpritesheetDimensions,
      hinakoAnimationAtlas,
      PLAYER
   );
   mGameState.badguy = new Entity(
      {mOrigin.x, mOrigin.y - 200.0f},
      {100 * sizeRatio, 100},
      badTextures,
      ATLAS,
      badDimensions,
      bad,
      NPC
   );
   mGameState.badguy->setAIType(BOUNCER);
   mGameState.badguy->setSpeed(100);
   mGameState.hinako->setJumpingPower(550.0f);
   mGameState.hinako->setColliderDimensions({
      mGameState.hinako->getScale().x / 1.5f,
      mGameState.hinako->getScale().y / 1.5f
   });
   mGameState.hinako->setAcceleration({0.0f, ACCELERATION_OF_GRAVITY});
   mGameState.hinako->setFrameSpeed(Entity::DEFAULT_FRAME_SPEED / 2);

}

void DungeonL3::update(float deltaTime)
{
   UpdateMusicStream(mGameState.bgm);

   mGameState.hinako->update(
      deltaTime,      // delta time / fixed timestep
      nullptr,        // player
      mGameState.map, // map
      mGameState.badguy,        // collidable entities
      1                 // col. entity count
   );
   mGameState.badguy->update(
      deltaTime,      // delta time / fixed timestep
      mGameState.hinako,        // player
      mGameState.map, // map
      nullptr,        // collidable entities
      0              // col. entity count
   );


   
   if (mGameState.hinako->getPosition().x > mGameState.map->getRightBoundary()) {

      mGameState.nextSceneID = ENDWIN;
      

   }
   if (mGameState.hinako->getPosition().y > mGameState.map->getBottomBoundary()) {

      mGameState.nextSceneID = ENDLOSE;
      

   }
}

void DungeonL3::render()
{
   ClearBackground(ColorFromHex("#50C878"));

   mGameState.map->render();
   mGameState.hinako->render();
   mGameState.badguy->render();
}

void DungeonL3::shutdown()
{
   delete mGameState.hinako;
   delete mGameState.map;
   UnloadSound(mGameState.winSound);

   UnloadMusicStream(mGameState.bgm);
}