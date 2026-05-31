#ifndef LEVEL3_H
#define LEVEL3_H

#include <vector>
#include "game.h"

class Level3 {
public:
    static void build(std::vector<Game::WallLine>& walls, int screenWidth, int screenHeight);
    static int getEnemyCount() { return 6; }
    static float getEnemySpeed() { return 5.0f; }
    static const char* getLevelName() { return "Final Battlefield"; }
};

#endif