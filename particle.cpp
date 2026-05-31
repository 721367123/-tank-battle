#include "particle.h"
#include <cmath>

ParticleEmitter::ParticleEmitter(Vector2 pos, Color color) {
    position = pos;
    particleColor = color;
    finished = false;
    
    // 创建20个粒子
    for (int i = 0; i < 20; i++) {
        Particle p;
        p.position = position;
        p.velocity = {
            (float)(GetRandomValue(-100, 100)) / 10.0f,
            (float)(GetRandomValue(-100, 100)) / 10.0f
        };
        p.color = color;
        p.life = 1.0f;
        p.maxLife = 1.0f;
        particles.push_back(p);
    }
}

ParticleEmitter::~ParticleEmitter() {}

void ParticleEmitter::update() {
    bool allDead = true;
    
    for (auto& p : particles) {
        if (p.life > 0) {
            allDead = false;
            p.position.x += p.velocity.x;
            p.position.y += p.velocity.y;
            p.life -= 0.02f;
            p.color.a = (unsigned char)(255 * p.life);
        }
    }
    
    finished = allDead;
}

void ParticleEmitter::draw() {
    for (const auto& p : particles) {
        if (p.life > 0) {
            DrawCircle(p.position.x, p.position.y, 3, p.color);
        }
    }
}