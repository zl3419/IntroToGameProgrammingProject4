#include "Scene.h"



class DungeonL1 : public Scene {
private:
    unsigned int mLevelData[16 * 8] = {
        4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,3,
        4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4,0,
        4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0,0,
        4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0,0,
        4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0,0,
        4, 4, 4, 4, 2, 4, 4, 4, 4, 4, 4, 4, 4, 4, 0,0,
        4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 0,0,
        4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 0,0
    };

public:
    static constexpr float TILE_DIMENSION       = 75.0f,
                        ACCELERATION_OF_GRAVITY = 981.0f,
                        END_GAME_THRESHOLD      = 800.0f;

    DungeonL1();
    DungeonL1(Vector2 origin, const char *bgHexCode);
    ~DungeonL1();
    
    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
    void processEnter() override {;}

};