#include "level2.h"

void Level2::build(std::vector<WallLine>& walls, int screenWidth, int screenHeight) {
    walls.clear();
    WallLine wall;
    
    // 外边框
    wall.start = {50.0f, 50.0f}; 
    wall.end = {(float)screenWidth - 50.0f, 50.0f}; 
    walls.push_back(wall);
    
    wall.start = {50.0f, (float)screenHeight - 50.0f}; 
    wall.end = {(float)screenWidth - 50.0f, (float)screenHeight - 50.0f}; 
    walls.push_back(wall);
    
    wall.start = {50.0f, 50.0f}; 
    wall.end = {50.0f, (float)screenHeight - 50.0f}; 
    walls.push_back(wall);
    
    wall.start = {(float)screenWidth - 50.0f, 50.0f}; 
    wall.end = {(float)screenWidth - 50.0f, (float)screenHeight - 50.0f}; 
    walls.push_back(wall);
    
    // 多个十字墙
    for (int i = 0; i < 3; i++) {
        float y = 200.0f + i * 180.0f;
        wall.start = {200.0f, y}; 
        wall.end = {800.0f, y}; 
        walls.push_back(wall);
    }
    
    for (int i = 0; i < 2; i++) {
        float x = 350.0f + i * 300.0f;
        wall.start = {x, 100.0f}; 
        wall.end = {x, 700.0f}; 
        walls.push_back(wall);
    }
}