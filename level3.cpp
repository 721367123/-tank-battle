#include "level3.h"

void Level3::build(std::vector<WallLine>& walls, int screenWidth, int screenHeight) {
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
    
    // 密集迷宫
    for (int i = 0; i < 5; i++) {
        float y = 130.0f + i * 110.0f;
        wall.start = {150.0f, y}; 
        wall.end = {(float)screenWidth - 150.0f, y}; 
        walls.push_back(wall);
    }
    
    for (int i = 0; i < 4; i++) {
        float x = 200.0f + i * 200.0f;
        wall.start = {x, 100.0f}; 
        wall.end = {x, (float)screenHeight - 100.0f}; 
        walls.push_back(wall);
    }
    
    // 中心堡垒
    wall.start = {430.0f, 330.0f}; 
    wall.end = {570.0f, 330.0f}; 
    walls.push_back(wall);
    
    wall.start = {430.0f, 420.0f}; 
    wall.end = {570.0f, 420.0f}; 
    walls.push_back(wall);
    
    wall.start = {500.0f, 330.0f}; 
    wall.end = {500.0f, 420.0f}; 
    walls.push_back(wall);
}