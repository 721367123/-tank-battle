#ifndef LEVEL2_H
#define LEVEL2_H

#include <vector>
#include "game.h"

class Level2 {
public:
    static void build(std::vector<Game::WallLine>& walls, int screenWidth, int screenHeight);
    static int getEnemyCount() { return 4; }
    static float getEnemySpeed() { return 4.0f; }
    static const char* getLevelName() { return "Desert Fortress"; }
};

#endif