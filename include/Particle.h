#ifndef PARTICLE_H
#define PARTICLE_H

#include "GameObject.h"

class Particle : public GameObject {
public:
    Vector2 velocity;
    float lifeTime;
    float maxLifeTime;

    Particle(float x, float y, Vector2 vel, int col, float life) 
        : GameObject(x, y, 3, 3, col), velocity(vel), lifeTime(life), maxLifeTime(life) {}

    void update(float deltaTime) override {
        position += velocity * deltaTime;
        lifeTime -= deltaTime;
        
        if (lifeTime <= 0) {
            active = false;
        }
    }

    void draw() override {
        if (!active) return;
        setcolor(color);
        putpixel(position.x, position.y, color);
    }
};

#endif
