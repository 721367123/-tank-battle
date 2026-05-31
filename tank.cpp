#include "tank.h"
#include <cmath>

Tank::Tank(float x, float y, bool player) {
    position = {x, y};
    previousPosition = position;
    rotation = 0;
    lives = player ? 5 : 1;
    isPlayer = player;
    speed = player ? 5.0f : 3.0f;
    shootCooldown = 0;
    shootCooldownMax = player ? 30 : 60;
    invincible = false;
    invincibleTimer = 0;
    invincibleDuration = 180;
}

Tank::~Tank() {}

void Tank::update() {
    if (shootCooldown > 0) shootCooldown--;
    
    if (invincible) {
        invincibleTimer--;
        if (invincibleTimer <= 0) {
            invincible = false;
        }
    }
}
//绘制
void Tank::draw() {
    Color c = isPlayer ? BLUE : RED;
    
    if (invincible && isPlayer) {
        if ((int)invincibleTimer % 20 < 10) {
            c = LIGHTGRAY;
        } else {
            c = BLUE;
        }
        DrawCircleLines(position.x, position.y, 25, ColorAlpha(BLUE, 0.8f));
        DrawCircleLines(position.x, position.y, 30, ColorAlpha(BLUE, 0.4f));
    }
    
    DrawCircleV(position, 20, c);
    DrawCircleV(position, 15, DARKBLUE);
    
    float rad = (rotation - 90) * DEG2RAD;
    Vector2 barrel = {position.x + cosf(rad) * 25, position.y + sinf(rad) * 25};
    DrawLineEx(position, barrel, 6, DARKGRAY);
    DrawCircleV(position, 12, ColorAlpha(c, 0.8f));
    DrawRectangle((int)position.x - 25, (int)position.y - 15, 8, 30, DARKGRAY);
    DrawRectangle((int)position.x + 17, (int)position.y - 15, 8, 30, DARKGRAY);
}

void Tank::move(Vector2 dir) {
    previousPosition = position;
    position.x += dir.x * speed;
    position.y += dir.y * speed;
}

void Tank::undoMove() { position = previousPosition; }
void Tank::setRotation(float angle) { rotation = angle; }

void Tank::takeDamage() {
    if (!invincible) {
        lives--;
    }
}
//敌人活跃度
void Tank::activateShield() {
    if (!invincible) {
        invincible = true;
        invincibleTimer = invincibleDuration;
    }
}

bool Tank::canShoot() { return shootCooldown <= 0; }
void Tank::resetCooldown() { shootCooldown = shootCooldownMax; }
void Tank::setSpeed(float newSpeed) { speed = newSpeed; }
void Tank::setPosition(Vector2 newPos) { position = newPos; previousPosition = newPos; }
float Tank::getRotation() const { return rotation; }
//子弹碰撞检测
bool Tank::checkCollisionWithLine(Vector2 l1, Vector2 l2) {
    Vector2 lv = {l2.x - l1.x, l2.y - l1.y};
    float len = sqrt(lv.x*lv.x + lv.y*lv.y);
    if (len < 0.001f) return false;
    Vector2 ld = {lv.x/len, lv.y/len};
    Vector2 to = {position.x - l1.x, position.y - l1.y};
    float t = to.x*ld.x + to.y*ld.y;
    t = fmax(0, fmin(len, t));
    Vector2 cp = {l1.x + ld.x*t, l1.y + ld.y*t};
    float dx = position.x - cp.x, dy = position.y - cp.y;
    return sqrt(dx*dx+dy*dy) < 20;
}

bool Tank::checkCollisionWithPoint(Vector2 p) {
    float dx = position.x - p.x, dy = position.y - p.y;
    return sqrt(dx*dx+dy*dy) < 20;
}