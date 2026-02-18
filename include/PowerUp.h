#ifndef POWERUP_H
#define POWERUP_H

#include "GameObject.h"

enum PowerUpType { HEALTH_PACK, SPEED_BOOST };

class PowerUp : public GameObject {
public:
    PowerUpType type;
    float timer;

    PowerUp(float x, float y, PowerUpType t) : GameObject(x, y, 20, 20, CYAN), type(t), timer(10.0f) { // Disappear after 10s
        if (type == HEALTH_PACK) color = GREEN;
        else if (type == SPEED_BOOST) color = YELLOW;
    }

    void update(float deltaTime) override {
        timer -= deltaTime;
        if (timer <= 0) active = false;
    }

    void draw() override {
        setcolor(color);
        setfillstyle(SOLID_FILL, color);
        bar(position.x, position.y, position.x + size.x, position.y + size.y);
        setcolor(WHITE);
        if (type == HEALTH_PACK) {
            line(position.x + 10, position.y + 5, position.x + 10, position.y + 15);
            line(position.x + 5, position.y + 10, position.x + 15, position.y + 10);
        } else {
            line(position.x + 5, position.y + 15, position.x + 10, position.y + 5);
            line(position.x + 10, position.y + 5, position.x + 15, position.y + 15);
        }
    }
};

#endif
