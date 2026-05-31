#ifndef GAME_H
#define GAME_H

#include <raylib.h>
#include <vector>

class Tank;
class Bullet;

struct WallLine {
    Vector2 start;
    Vector2 end;
    bool destructible;
};

struct Particle {
    Vector2 position;
    Vector2 velocity;
    Color color;
    float life;
    float maxLife;
};

class Game {
private:
    const int screenWidth = 1024;
    const int screenHeight = 768;
    
    bool gameRunning;
    bool gamePaused;
    bool gameStarted;  // 是否已经开始游戏
    int score;
    int currentLevel;
    int difficulty;  // 0: 简单, 1: 困难
    
    class Tank* playerTank;
    std::vector<class Tank*> enemies;
    std::vector<class Bullet*> bullets;
    std::vector<WallLine> walls;
    std::vector<Particle> particles;
    
    void initWindow();
    void loadLevel(int level);
    void initGame();
    void update();
    void draw();
    void handleInput();
    void spawnEnemy();
    void checkCollisions();
    void drawUI();
    void gameOver();
    void nextLevel();
    void addExplosionEffect(Vector2 position);
    void drawStartMenu();  // 开始菜单
    
public:
    Game();
    ~Game();
    void run();
};

#endif