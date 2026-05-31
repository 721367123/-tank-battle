#ifndef TANK_H
#define TANK_H

#include <raylib.h>

class Tank {
private:
    Vector2 position;
    Vector2 previousPosition;
    float rotation;
    int lives;
    bool isPlayer;
    float speed;
    float shootCooldown;
    float shootCooldownMax;
    bool invincible;      // 无敌状态
    float invincibleTimer; // 无敌计时器
    float invincibleDuration; // 无敌持续时间
    
public:
    Tank(float x, float y, bool player);
    ~Tank();
    
    void update();
    void draw();
    void move(Vector2 direction);
    void undoMove();
    void setRotation(float angle);
    void takeDamage();
    void updateCooldown();
    bool canShoot();
    void resetCooldown();
    void setSpeed(float newSpeed);
    void setPosition(Vector2 newPos);
    float getRotation() const;
    void activateShield();  // 激活护盾
    bool isInvincible() const { return invincible; }  // 是否无敌
    
    bool checkCollisionWithLine(Vector2 lineStart, Vector2 lineEnd);
    bool checkCollisionWithPoint(Vector2 point);
    
    Vector2 getPosition() const { return position; }
    int getLives() const { return lives; }
};

#endif