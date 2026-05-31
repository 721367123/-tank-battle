#ifndef LEVEL1_H
#define LEVEL1_H

#include <vector>
#include "game.h"

class Level1 {
public:
    static void build(std::vector<Game::WallLine>& walls, int screenWidth, int screenHeight);
    static int getEnemyCount() { return 2; }
    static float getEnemySpeed() { return 3.0f; }
    static const char* getLevelName() { return "Forest Maze"; }
};

#endif