#ifndef BULLET_H
#define BULLET_H

#include "GameObject.h"

class Bullet : public GameObject {
public:
    float speed;
    Vector2 direction;

    Bullet(float x, float y, Vector2 dir) : GameObject(x, y, 5, 10, YELLOW), speed(400), direction(dir) {}

    void update(float deltaTime) override {
        position.y -= speed * deltaTime; // Currently only shooting up
        
        // Deactivate if off screen
        if (position.y < -50 || position.y > 650 || position.x < -50 || position.x > 850) {
            active = false;
        }
    }

    void draw() override {
        setcolor(color);
        setfillstyle(SOLID_FILL, color);
        fillellipse(position.x, position.y, size.x/2, size.y/2);
    }
};

#endif
