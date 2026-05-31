#include "wall.h"

Wall::Wall(float x, float y, bool dest) {
    rect = {x, y, 64, 64};
    destructible = dest;
    color = WHITE; // 白色墙壁
}

Wall::~Wall() {}

void Wall::draw() {
    if (!destructible) return;
    
    DrawRectangleRec(rect, color);
    
    // 添加纹理细节
    DrawRectangleLines(rect.x, rect.y, rect.width, rect.height, ColorAlpha(BLACK, 0.3f));
    
    // 砖块纹理
    for (int i = 0; i < 3; i++) {
        DrawLine(rect.x + i * 21, rect.y, rect.x + i * 21, rect.y + rect.height, ColorAlpha(BLACK, 0.2f));
    }
    for (int i = 0; i < 3; i++) {
        DrawLine(rect.x, rect.y + i * 21, rect.x + rect.width, rect.y + i * 21, ColorAlpha(BLACK, 0.2f));
    }
}