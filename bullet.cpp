#include "bullet.h"
#include <cmath>

Bullet::Bullet(Vector2 start, Vector2 dir, bool friendly) {
    position = start;
    float len = sqrt(dir.x*dir.x + dir.y*dir.y);
    if (len > 0) { direction.x = dir.x/len; direction.y = dir.y/len; }
    else direction = {0, -1};
    speed = 7.0f;
    this->friendly = friendly;
    active = true;
    bounceCount = 0;
    maxBounces = 4;  // 反弹4次后消失
    wallHitCount = 0;
}

Bullet::~Bullet() {}

void Bullet::update() {
    position.x += direction.x * speed;
    position.y += direction.y * speed;
}

void Bullet::draw() {
    DrawCircleV(position, 5, friendly ? ORANGE : RED);
    DrawCircleV(position, 3, YELLOW);
}

void Bullet::bounce(Vector2 ws, Vector2 we) {
    bounceCount++;
    wallHitCount++;
    
    if (bounceCount >= maxBounces) { 
        active = false; 
        return; 
    }
    
    Vector2 wv = {we.x - ws.x, we.y - ws.y};
    float len = sqrt(wv.x*wv.x + wv.y*wv.y);
    if (len > 0) { wv.x /= len; wv.y /= len; }
    Vector2 n = {-wv.y, wv.x};
    float dot = direction.x*n.x + direction.y*n.y;
    direction.x -= 2 * dot * n.x;
    direction.y -= 2 * dot * n.y;
    len = sqrt(direction.x*direction.x + direction.y*direction.y);
    if (len > 0) { direction.x /= len; direction.y /= len; }
}

bool Bullet::checkCollisionWithLine(Vector2 l1, Vector2 l2) {
    Vector2 lv = {l2.x - l1.x, l2.y - l1.y};
    float len = sqrt(lv.x*lv.x + lv.y*lv.y);
    if (len < 0.001f) return false;
    Vector2 ld = {lv.x/len, lv.y/len};
    Vector2 to = {position.x - l1.x, position.y - l1.y};
    float t = to.x*ld.x + to.y*ld.y;
    t = fmax(0, fmin(len, t));
    Vector2 cp = {l1.x + ld.x*t, l1.y + ld.y*t};
    float dx = position.x - cp.x, dy = position.y - cp.y;
    return sqrt(dx*dx+dy*dy) < 5;
}