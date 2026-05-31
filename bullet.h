#ifndef BULLET_H
#define BULLET_H

#include <raylib.h>

class Bullet {
private:
    Vector2 position;
    Vector2 direction;
    float speed;
    bool friendly;
    bool active;
    int bounceCount;
    int maxBounces;
    int wallHitCount;
    
public:
    Bullet(Vector2 startPos, Vector2 targetDir, bool isFriendly);
    ~Bullet();
    
    void update();
    void draw();
    void bounce(Vector2 wallStart, Vector2 wallEnd);
    void incrementWallHit() { wallHitCount++; }
    
    int getWallHitCount() const { return wallHitCount; }
    int getBounceCount() const { return bounceCount; }
    int getMaxBounces() const { return maxBounces; }  // 添加这个方法
    
    Vector2 getPosition() const { return position; }
    bool isFriendly() const { return friendly; }
    bool isActive() const { return active; }
    bool checkCollisionWithLine(Vector2 lineStart, Vector2 lineEnd);
};

#endif