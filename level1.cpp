#include "level1.h"

void Level1::build(std::vector<WallLine>& walls, int screenWidth, int screenHeight) {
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
    
    // 简单十字墙
    wall.start = {400.0f, 200.0f}; 
    wall.end = {600.0f, 200.0f}; 
    walls.push_back(wall);
    
    wall.start = {400.0f, 500.0f}; 
    wall.end = {600.0f, 500.0f}; 
    walls.push_back(wall);
    
    wall.start = {500.0f, 200.0f}; 
    wall.end = {500.0f, 500.0f}; 
    walls.push_back(wall);
}