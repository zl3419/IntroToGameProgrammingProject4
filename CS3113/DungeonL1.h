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
    float mClassroomRatio;
    bool mDoorHasBeenFound;
    bool mSheHasKey;
    bool mDoorHasBeenOpened;
    int mTimeOfThisScene;
    int mTimeSheFoundDoor;
    int mTimeDoorOpens;
public:

    DungeonL1();
    DungeonL1(Vector2 origin, const char *bgHexCode);
    ~DungeonL1();
    
    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;

    void processEnter() override {;}
    bool resolveLines();
    bool getSheHasKey() const override {return mSheHasKey;}
    int getSceneNumber() override {return 1;}
    bool getDoorHasBeenOpened() const override {return mDoorHasBeenOpened;}
};