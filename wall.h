#ifndef WALL_H
#define WALL_H

#include <raylib.h>

class Wall {
private:
    Rectangle rect;
    bool destructible;
    Color color;
    
public:
    Wall(float x, float y, bool dest);
    ~Wall();
    
    void draw();
    
    Rectangle getCollisionRect() const { return rect; }
    bool isDestructible() const { return destructible; }
    void destroy() { destructible = false; }
};

#endif