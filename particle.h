#ifndef PARTICLE_H
#define PARTICLE_H

#include <raylib.h>
#include <vector>

struct Particle {
    Vector2 position;
    Vector2 velocity;
    Color color;
    float life;
    float maxLife;
};

class ParticleEmitter {
private:
    std::vector<Particle> particles;
    Vector2 position;
    Color particleColor;
    bool finished;
    
public:
    ParticleEmitter(Vector2 pos, Color color);
    ~ParticleEmitter();
    
    void update();
    void draw();
    bool isFinished() const { return finished; }
};

#endif