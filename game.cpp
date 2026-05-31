#include "game.h"
#include "tank.h"
#include "bullet.h"
#include <cmath>
#include <cstdlib>
#include <ctime>

Game::Game() {
    gameRunning = true;
    gamePaused = false;
    gameStarted = false;
    score = 0;
    currentLevel = 1;
    difficulty = 0;
    playerTank = nullptr;
    initWindow();
}

Game::~Game() {
    for (auto e : enemies) delete e;
    for (auto b : bullets) delete b;
    if (playerTank) delete playerTank;
    CloseWindow();
}

void Game::initWindow() {
    InitWindow(screenWidth, screenHeight, "Tank Battle");
    SetTargetFPS(60);
    srand((unsigned int)time(NULL));
}

void Game::drawStartMenu() {
    BeginDrawing();
    ClearBackground(WHITE);
    
    DrawText("TANK BATTLE", screenWidth/2 - 150, 120, 50, DARKGRAY);
    DrawText("Select Difficulty:", screenWidth/2 - 120, 220, 30, DARKGRAY);
    
    if (difficulty == 0) {
        DrawRectangle(screenWidth/2 - 150, 280, 300, 50, GREEN);
        DrawText("EASY", screenWidth/2 - 35, 295, 30, WHITE);
    } else {
        DrawRectangleLines(screenWidth/2 - 150, 280, 300, 50, GREEN);
        DrawText("EASY", screenWidth/2 - 35, 295, 30, GREEN);
    }
    
    if (difficulty == 1) {
        DrawRectangle(screenWidth/2 - 150, 350, 300, 50, RED);
        DrawText("HARD", screenWidth/2 - 35, 365, 30, WHITE);
    } else {
        DrawRectangleLines(screenWidth/2 - 150, 350, 300, 50, RED);
        DrawText("HARD", screenWidth/2 - 35, 365, 30, RED);
    }
    
    DrawText("Press UP / DOWN to change", screenWidth/2 - 150, 440, 20, DARKGRAY);
    DrawText("Press R to START", screenWidth/2 - 100, 500, 25, BLUE);
    
    EndDrawing();
}

void Game::addExplosionEffect(Vector2 position) {
    for (int i = 0; i < 25; i++) {
        Particle p;
        p.position = position;
        p.velocity = {(float)(rand() % 200 - 100) / 20.0f,
                      (float)(rand() % 200 - 100) / 20.0f};
        p.color = (rand() % 2 == 0) ? ORANGE : RED;
        p.life = 1.0f;
        p.maxLife = 1.0f;
        particles.push_back(p);
    }
}

void Game::spawnEnemy() {
    int x, y;
    bool validPosition = false;
    int attempts = 0;
    
    while (!validPosition && attempts < 50) {
        // 随机选择生成区域
        int area = rand() % 4;
        
        switch(area) {
            case 0: // 左上区域
                x = rand() % 300 + 100;
                y = rand() % 300 + 100;
                break;
            case 1: // 右上区域
                x = rand() % 300 + screenWidth - 400;
                y = rand() % 300 + 100;
                break;
            case 2: // 左下区域
                x = rand() % 300 + 100;
                y = rand() % 300 + screenHeight - 400;
                break;
            case 3: // 右下区域
                x = rand() % 300 + screenWidth - 400;
                y = rand() % 300 + screenHeight - 400;
                break;
        }
        
        // 检查是否离玩家太近
        float dx = x - playerTank->getPosition().x;
        float dy = y - playerTank->getPosition().y;
        float dist = sqrt(dx*dx + dy*dy);
        
        // 检查是否离其他敌人太近
        bool tooCloseToEnemy = false;
        for (auto e : enemies) {
            Vector2 ep = e->getPosition();
            float edx = x - ep.x;
            float edy = y - ep.y;
            float edist = sqrt(edx*edx + edy*edy);
            if (edist < 150) {
                tooCloseToEnemy = true;
                break;
            }
        }
        
        if (dist > 200 && !tooCloseToEnemy) {
            validPosition = true;
        }
        
        attempts++;
    }
    
    // 如果找不到合适位置，放在角落
    if (!validPosition) {
        x = screenWidth - 150;
        y = 150;
    }
    
    enemies.push_back(new Tank((float)x, (float)y, false));
}

void Game::loadLevel(int level) {
    for (auto e : enemies) delete e;
    enemies.clear();
    for (auto b : bullets) delete b;
    bullets.clear();
    walls.clear();
    particles.clear();
    
    WallLine w;
    
    // 外边框（不可破坏）
    w.start = {50.0f, 50.0f}; 
    w.end = {(float)screenWidth - 50.0f, 50.0f};
    w.destructible = false;
    walls.push_back(w);
    
    w.start = {50.0f, (float)screenHeight - 50.0f}; 
    w.end = {(float)screenWidth - 50.0f, (float)screenHeight - 50.0f};
    w.destructible = false;
    walls.push_back(w);
    
    w.start = {50.0f, 50.0f}; 
    w.end = {50.0f, (float)screenHeight - 50.0f};
    w.destructible = false;
    walls.push_back(w);
    
    w.start = {(float)screenWidth - 50.0f, 50.0f}; 
    w.end = {(float)screenWidth - 50.0f, (float)screenHeight - 50.0f};
    w.destructible = false;
    walls.push_back(w);
    
    if (level == 1) {
        for (int i = 0; i < 4; i++) {
            float y = 150.0f + i * 150.0f;
            w.start = {150.0f, y}; 
            w.end = {screenWidth - 150.0f, y};
            w.destructible = true;
            walls.push_back(w);
        }
        
        for (int i = 0; i < 3; i++) {
            float x = 250.0f + i * 250.0f;
            w.start = {x, 100.0f}; 
            w.end = {x, screenHeight - 100.0f};
            w.destructible = true;
            walls.push_back(w);
        }
        
        for (int i = 0; i < 6; i++) {
            float x = 180.0f + i * 130.0f;
            float y = 200.0f + (i % 3) * 180.0f;
            w.start = {x, y}; 
            w.end = {x + 40.0f, y};
            w.destructible = true;
            walls.push_back(w);
            w.start = {x, y + 60.0f}; 
            w.end = {x + 40.0f, y + 60.0f};
            w.destructible = true;
            walls.push_back(w);
        }
        
    } else if (level == 2) {
        for (int i = 0; i < 7; i++) {
            float y = 100.0f + i * 85.0f;
            w.start = {80.0f, y}; 
            w.end = {screenWidth - 80.0f, y};
            w.destructible = true;
            walls.push_back(w);
        }
        
        for (int i = 0; i < 5; i++) {
            float x = 150.0f + i * 170.0f;
            w.start = {x, 60.0f}; 
            w.end = {x, screenHeight - 60.0f};
            w.destructible = true;
            walls.push_back(w);
        }
        
        for (int i = 0; i < 8; i++) {
            float x = 120.0f + i * 100.0f;
            float y = 180.0f + (i % 2) * 300.0f;
            w.start = {x, y}; 
            w.end = {x + 50.0f, y};
            w.destructible = true;
            walls.push_back(w);
            w.start = {x, y + 40.0f}; 
            w.end = {x + 50.0f, y + 40.0f};
            w.destructible = true;
            walls.push_back(w);
        }
        
    } else if (level == 3) {
        for (int i = 0; i < 9; i++) {
            float y = 90.0f + i * 70.0f;
            w.start = {70.0f, y}; 
            w.end = {screenWidth - 70.0f, y};
            w.destructible = true;
            walls.push_back(w);
        }
        
        for (int i = 0; i < 6; i++) {
            float x = 130.0f + i * 140.0f;
            w.start = {x, 50.0f}; 
            w.end = {x, screenHeight - 50.0f};
            w.destructible = true;
            walls.push_back(w);
        }
        
        for (int i = -2; i <= 2; i++) {
            for (int j = -2; j <= 2; j++) {
                if (i == 0 && j == 0) continue;
                float x = screenWidth/2.0f + i * 50.0f;
                float y = screenHeight/2.0f + j * 50.0f;
                w.start = {x, y}; 
                w.end = {x + 30.0f, y};
                w.destructible = true;
                walls.push_back(w);
                w.start = {x, y + 30.0f}; 
                w.end = {x + 30.0f, y + 30.0f};
                w.destructible = true;
                walls.push_back(w);
            }
        }
        
        for (int i = 0; i < 4; i++) {
            float offset = i * 50.0f;
            w.start = {80.0f + offset, 80.0f}; 
            w.end = {80.0f + offset + 30.0f, 80.0f};
            w.destructible = true;
            walls.push_back(w);
            w.start = {80.0f, 80.0f + offset}; 
            w.end = {80.0f, 80.0f + offset + 30.0f};
            w.destructible = true;
            walls.push_back(w);
            
            w.start = {screenWidth - 110.0f - offset, 80.0f}; 
            w.end = {screenWidth - 80.0f - offset, 80.0f};
            w.destructible = true;
            walls.push_back(w);
            w.start = {screenWidth - 80.0f, 80.0f + offset}; 
            w.end = {screenWidth - 80.0f, 80.0f + offset + 30.0f};
            w.destructible = true;
            walls.push_back(w);
            
            w.start = {80.0f + offset, screenHeight - 110.0f}; 
            w.end = {80.0f + offset + 30.0f, screenHeight - 80.0f};
            w.destructible = true;
            walls.push_back(w);
            w.start = {80.0f, screenHeight - 110.0f + offset}; 
            w.end = {80.0f, screenHeight - 80.0f + offset};
            w.destructible = true;
            walls.push_back(w);
            
            w.start = {screenWidth - 110.0f - offset, screenHeight - 110.0f}; 
            w.end = {screenWidth - 80.0f - offset, screenHeight - 80.0f};
            w.destructible = true;
            walls.push_back(w);
            w.start = {screenWidth - 80.0f, screenHeight - 110.0f + offset}; 
            w.end = {screenWidth - 80.0f, screenHeight - 80.0f + offset};
            w.destructible = true;
            walls.push_back(w);
        }
        
        for (int i = 0; i < 12; i++) {
            float x = 150.0f + i * 70.0f;
            float y = 300.0f + (i % 3) * 100.0f;
            w.start = {x, y}; 
            w.end = {x + 35.0f, y};
            w.destructible = true;
            walls.push_back(w);
            w.start = {x, y + 250.0f}; 
            w.end = {x + 35.0f, y + 250.0f};
            w.destructible = true;
            walls.push_back(w);
        }
    }
    
    if (playerTank) delete playerTank;
    playerTank = new Tank(100.0f, (float)screenHeight - 100.0f, true);
    
    int enemyCount = (level == 1) ? 3 : (level == 2 ? 5 : 7);
    float enemySpeed = (level == 1) ? 5.0f : (level == 2 ? 6.0f : 7.0f);
    
    if (difficulty == 1) {
        enemyCount = (level == 1) ? 5 : (level == 2 ? 7 : 9);
        enemySpeed = (level == 1) ? 6.0f : (level == 2 ? 7.0f : 8.0f);
    }
    
    for (int i = 0; i < enemyCount; i++) {
        spawnEnemy();
    }
    for (auto e : enemies) {
        e->setSpeed(enemySpeed);
    }
}

void Game::initGame() {
    gameStarted = true;
    gameRunning = true;
    gamePaused = false;
    score = 0;
    currentLevel = 1;
    loadLevel(1);
}

void Game::nextLevel() {
    currentLevel++;
    if (currentLevel <= 3) {
        loadLevel(currentLevel);
    } else {
        gameOver();
    }
}

void Game::handleInput() {
    if (!gameStarted) {
        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_DOWN)) {
            difficulty = 1 - difficulty;
        }
        if (IsKeyPressed(KEY_R)) {
            initGame();
        }
        return;
    }
    
    if (IsKeyPressed(KEY_P)) gamePaused = !gamePaused;
    if (gamePaused) return;
    
    // Q键激活护盾
    if (IsKeyPressed(KEY_Q) && !playerTank->isInvincible()) {
        playerTank->activateShield();
    }
    
    Vector2 movement = {0, 0};
    if (IsKeyDown(KEY_W)) movement.y -= 1;
    if (IsKeyDown(KEY_S)) movement.y += 1;
    if (IsKeyDown(KEY_A)) movement.x -= 1;
    if (IsKeyDown(KEY_D)) movement.x += 1;
    
    if (movement.x != 0 || movement.y != 0) {
        float len = sqrt(movement.x * movement.x + movement.y * movement.y);
        movement.x /= len;
        movement.y /= len;
        float angle = atan2(movement.y, movement.x) * 180.0f / 3.14159f + 90.0f;
        playerTank->setRotation(angle);
        playerTank->move(movement);
        
        for (auto& w : walls) {
            if (playerTank->checkCollisionWithLine(w.start, w.end)) {
                playerTank->undoMove();
                break;
            }
        }
        
        Vector2 pos = playerTank->getPosition();
        if (pos.x < 60) { pos.x = 60; playerTank->setPosition(pos); }
        if (pos.x > screenWidth - 60) { pos.x = screenWidth - 60; playerTank->setPosition(pos); }
        if (pos.y < 60) { pos.y = 60; playerTank->setPosition(pos); }
        if (pos.y > screenHeight - 60) { pos.y = screenHeight - 60; playerTank->setPosition(pos); }
    }
    
    if (IsKeyPressed(KEY_SPACE) && playerTank->canShoot()) {
        float radAngle = (playerTank->getRotation() - 90.0f) * 3.14159f / 180.0f;
        Vector2 dir = {cosf(radAngle), sinf(radAngle)};
        bullets.push_back(new Bullet(playerTank->getPosition(), dir, true));
        playerTank->resetCooldown();
    }
}

void Game::update() {
    if (!gameStarted || !gameRunning || gamePaused) return;
    
    playerTank->update();
    
    // 更新敌人
    for (auto it = enemies.begin(); it != enemies.end();) {
        (*it)->update();
        
        static std::vector<int> enemyMoveTimers;
        if (enemyMoveTimers.size() < enemies.size()) {
            enemyMoveTimers.resize(enemies.size(), 0);
        }
        
        int idx = std::distance(enemies.begin(), it);
        enemyMoveTimers[idx]++;
        
        // 简单模式移动频率更低（60帧一次），困难模式保持30帧
        int moveInterval = (difficulty == 0) ? 60 : 30;
        
        if (enemyMoveTimers[idx] >= moveInterval) {
            enemyMoveTimers[idx] = 0;
            
            int moveType = rand() % 100;
            Vector2 dir = {0, 0};
            
            if (difficulty == 0) {
                // 简单模式：35%追击，15%随机，50%静止
                if (moveType < 35) {
                    dir = {playerTank->getPosition().x - (*it)->getPosition().x, 
                           playerTank->getPosition().y - (*it)->getPosition().y};
                    float len = sqrt(dir.x * dir.x + dir.y * dir.y);
                    if (len > 0) {
                        dir.x /= len;
                        dir.y /= len;
                    }
                    float angle = atan2(dir.y, dir.x) * 180.0f / 3.14159f + 90.0f;
                    (*it)->setRotation(angle);
                    (*it)->move(dir);
                    
                    for (auto& w : walls) {
                        if ((*it)->checkCollisionWithLine(w.start, w.end)) {
                            (*it)->undoMove();
                            break;
                        }
                    }
                } else if (moveType < 50) {
                    // 15%随机移动
                    dir = {(float)(rand() % 150 - 75) / 100.0f,
                           (float)(rand() % 150 - 75) / 100.0f};
                    float len = sqrt(dir.x * dir.x + dir.y * dir.y);
                    if (len > 0) {
                        dir.x /= len;
                        dir.y /= len;
                    }
                    float angle = atan2(dir.y, dir.x) * 180.0f / 3.14159f + 90.0f;
                    (*it)->setRotation(angle);
                    (*it)->move(dir);
                    
                    for (auto& w : walls) {
                        if ((*it)->checkCollisionWithLine(w.start, w.end)) {
                            (*it)->undoMove();
                            break;
                        }
                    }
                }
                // 50%静止，不移动
            } else {
                // 困难模式：85%追击，15%随机，0%静止
                if (moveType < 85) {
                    dir = {playerTank->getPosition().x - (*it)->getPosition().x, 
                           playerTank->getPosition().y - (*it)->getPosition().y};
                    float len = sqrt(dir.x * dir.x + dir.y * dir.y);
                    if (len > 0) {
                        dir.x /= len;
                        dir.y /= len;
                    }
                } else {
                    dir = {(float)(rand() % 200 - 100) / 100.0f,
                           (float)(rand() % 200 - 100) / 100.0f};
                    float len = sqrt(dir.x * dir.x + dir.y * dir.y);
                    if (len > 0) {
                        dir.x /= len;
                        dir.y /= len;
                    }
                }
                
                if (dir.x != 0 || dir.y != 0) {
                    float angle = atan2(dir.y, dir.x) * 180.0f / 3.14159f + 90.0f;
                    (*it)->setRotation(angle);
                    (*it)->move(dir);
                    
                    for (auto& w : walls) {
                        if ((*it)->checkCollisionWithLine(w.start, w.end)) {
                            (*it)->undoMove();
                            break;
                        }
                    }
                }
            }
        } else {
            // 非决策帧，保持移动（只对困难模式有效）
            if (difficulty == 1) {
                Vector2 dir = {cosf(((*it)->getRotation() - 90) * 3.14159f / 180.0f),
                               sinf(((*it)->getRotation() - 90) * 3.14159f / 180.0f)};
                (*it)->move(dir);
                
                for (auto& w : walls) {
                    if ((*it)->checkCollisionWithLine(w.start, w.end)) {
                        (*it)->undoMove();
                        break;
                    }
                }
            }
        }
        
        Vector2 pos = (*it)->getPosition();
        if (pos.x < 60) { pos.x = 60; (*it)->setPosition(pos); }
        if (pos.x > screenWidth - 60) { pos.x = screenWidth - 60; (*it)->setPosition(pos); }
        if (pos.y < 60) { pos.y = 60; (*it)->setPosition(pos); }
        if (pos.y > screenHeight - 60) { pos.y = screenHeight - 60; (*it)->setPosition(pos); }
        
        // 射击频率：简单模式更低
        int shootInterval = (difficulty == 0) ? 150 : 60;
        if (rand() % shootInterval == 0 && (*it)->canShoot()) {
            Vector2 target = playerTank->getPosition();
            Vector2 shootDir = {target.x - (*it)->getPosition().x, target.y - (*it)->getPosition().y};
            float shootLen = sqrt(shootDir.x * shootDir.x + shootDir.y * shootDir.y);
            if (shootLen > 0) {
                shootDir.x /= shootLen;
                shootDir.y /= shootLen;
            }
            bullets.push_back(new Bullet((*it)->getPosition(), shootDir, false));
            (*it)->resetCooldown();
        }
        
        it++;
    }
    
    // 更新子弹
    for (auto it = bullets.begin(); it != bullets.end();) {
        (*it)->update();
        Vector2 pos = (*it)->getPosition();
        if (pos.x < -50 || pos.x > screenWidth + 50 || pos.y < -50 || pos.y > screenHeight + 50) {
            delete *it;
            it = bullets.erase(it);
        } else {
            it++;
        }
    }
    
    checkCollisions();
    
    // 更新粒子特效
    for (int i = 0; i < particles.size(); i++) {
        particles[i].position.x += particles[i].velocity.x;
        particles[i].position.y += particles[i].velocity.y;
        particles[i].life -= 0.03f;
        
        if (particles[i].life <= 0) {
            particles.erase(particles.begin() + i);
            i--;
        }
    }
    
    if (playerTank->getLives() <= 0) {
        gameOver();
        return;
    }
    
    if (enemies.empty()) nextLevel();
}
//子弹碰撞检测
void Game::checkCollisions() {
    for (auto it = bullets.begin(); it != bullets.end();) {
        Bullet* b = *it;
        bool hit = false;
        bool wallDestroyed = false;
        
        for (auto wit = walls.begin(); wit != walls.end();) {
            WallLine& w = *wit;
            if (b->checkCollisionWithLine(w.start, w.end)) {
                if (w.destructible) {
                    b->incrementWallHit();
                    
                    if (b->getWallHitCount() >= 2) {
                        wit = walls.erase(wit);
                        wallDestroyed = true;
                        hit = true;
                        break;
                    } else {
                        b->bounce(w.start, w.end);
                        wit++;
                        break;
                    }
                } else {
                    b->bounce(w.start, w.end);
                    wit++;
                    break;
                }
            } else {
                wit++;
            }
        }
        
        if (wallDestroyed) {
            delete b;
            it = bullets.erase(it);
            continue;
        }
        
        // 检查反弹次数
        if (b->getBounceCount() >= b->getMaxBounces()) {
            delete b;
            it = bullets.erase(it);
            continue;
        }
        
        if (!b->isFriendly() && playerTank->checkCollisionWithPoint(b->getPosition())) {
            playerTank->takeDamage();
            delete b;
            it = bullets.erase(it);
            continue;
        }
        
        if (b->isFriendly()) {
            for (auto eit = enemies.begin(); eit != enemies.end();) {
                if ((*eit)->checkCollisionWithPoint(b->getPosition())) {
                    addExplosionEffect((*eit)->getPosition());
                    delete *eit;
                    eit = enemies.erase(eit);
                    score += 100;
                    delete b;
                    it = bullets.erase(it);
                    hit = true;
                    break;
                } else {
                    eit++;
                }
            }
        }
        
        if (!hit) it++;
    }
}
//绘制
void Game::draw() {
    if (!gameStarted) {
        drawStartMenu();
        return;
    }
    
    BeginDrawing();
    ClearBackground(WHITE);
    
    for (auto& w : walls) {
        Color wallColor = w.destructible ? DARKGRAY : BLACK;
        DrawLineEx(w.start, w.end, 5.0f, wallColor);
    }
    
    playerTank->draw();
    for (auto e : enemies) e->draw();
    for (auto b : bullets) b->draw();
    
    for (auto& p : particles) {
        Color c = p.color;
        c.a = (unsigned char)(255 * p.life);
        DrawCircle(p.position.x, p.position.y, 4 * p.life, c);
    }
    
    drawUI();
    
    if (gamePaused) {
        DrawRectangle(0, 0, screenWidth, screenHeight, ColorAlpha(BLACK, 0.7f));
        DrawText("PAUSED", screenWidth/2 - 50, screenHeight/2, 40, WHITE);
    }
    
    EndDrawing();
}

void Game::drawUI() {
    DrawText(TextFormat("Lives: %d", playerTank->getLives()), 20, 20, 25, RED);
    
    // 显示护盾状态
    if (playerTank->isInvincible()) {
        DrawText("SHIELD ACTIVE", 20, 55, 20, SKYBLUE);
    } else {
        DrawText("Press Q for Shield (3s)", 20, 55, 15, DARKGRAY);
    }
    
    DrawText(TextFormat("Score: %d", score), screenWidth - 150, 20, 30, DARKGRAY);
    DrawText(TextFormat("Level: %d", currentLevel), screenWidth - 150, 60, 20, DARKGRAY);
    DrawText(TextFormat("Enemies: %d", (int)enemies.size()), screenWidth - 150, 90, 20, DARKGRAY);
    
    const char* diffText = (difficulty == 0) ? "Easy" : "Hard";
    Color diffColor = (difficulty == 0) ? GREEN : RED;
    DrawText(TextFormat("Difficulty: %s", diffText), screenWidth - 150, 120, 20, diffColor);
    
    DrawText("WASD: Move | SPACE: Shoot | Q: Shield | P: Pause", 20, screenHeight - 30, 15, DARKGRAY);
}
void Game::gameOver() {
    gameRunning = false;
    gameStarted = false;
}
//游戏运行
void Game::run() {
    while (!WindowShouldClose()) {
        handleInput();
        update();
        draw();
    }
    
    while (!WindowShouldClose() && !gameRunning && !gameStarted) {
        BeginDrawing();
        ClearBackground(WHITE);
        
        if (currentLevel > 3) {
            DrawText("YOU WIN!", screenWidth/2 - 80, screenHeight/2 - 40, 50, GREEN);
            DrawText(TextFormat("Final Score: %d", score), screenWidth/2 - 80, screenHeight/2 + 20, 30, DARKGRAY);
        } else {
            DrawText("GAME OVER", screenWidth/2 - 100, screenHeight/2 - 40, 50, RED);
            DrawText(TextFormat("Score: %d", score), screenWidth/2 - 80, screenHeight/2 + 20, 30, DARKGRAY);
        }
        DrawText("Press R to restart", screenWidth/2 - 100, screenHeight/2 + 80, 20, DARKGRAY);
        DrawText("Press ESC to exit", screenWidth/2 - 90, screenHeight/2 + 110, 20, DARKGRAY);
        
        EndDrawing();
        
        if (IsKeyPressed(KEY_R)) {
            gameRunning = true;
            gameStarted = false;
            score = 0;
            currentLevel = 1;
            difficulty = 0;
            
            for (auto e : enemies) delete e;
            enemies.clear();
            for (auto b : bullets) delete b;
            bullets.clear();
            if (playerTank) delete playerTank;
            playerTank = nullptr;
            
            while (!WindowShouldClose() && !gameStarted) {
                handleInput();
                drawStartMenu();
            }
        }
        
        if (IsKeyPressed(KEY_ESCAPE)) break;
    }
}