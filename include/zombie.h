#ifndef ZOMBIE_H
#define ZOMBIE_H

#include "Entity.h"

enum ZombieType { NORMAL, FAST, TANK, BOSS };

class Zombie : public Entity {
public:
    ZombieType type;

    Zombie(float x, float y, ZombieType t) : Entity(x, y, 30, 30, RED, 50, 50, 10), type(t) {
        switch(type) {
            case FAST:
                speed = 100;
                health = 30;
                color = GREEN;
                size = Vector2(25, 25);
                break;
            case TANK:
                speed = 25;
                health = 150;
                maxHealth = 150;
                color = MAGENTA;
                size = Vector2(40, 40);
                damage = 20;
                break;
            case BOSS:
                speed = 35;
                health = 500;
                maxHealth = 500;
                color = DARKGRAY;
                size = Vector2(80, 80);
                damage = 50;
                break;
            case NORMAL:
            default:
                break;
        }
    }

    void update(float deltaTime) override {} // Placeholder, needs target to move towards
    
    void update(float deltaTime, Vector2 playerPos) {
        // Simple chasing AI
        Vector2 dir = (playerPos - position).normalized();
        position += dir * speed * deltaTime;
    }

    void draw() override {
        setcolor(color);
        setfillstyle(SOLID_FILL, color);
        
        if (type == BOSS) {
             // Draw Boss with more detail (outline)
             bar(position.x, position.y, position.x + size.x, position.y + size.y);
             setcolor(WHITE);
             rectangle(position.x, position.y, position.x + size.x, position.y + size.y);
             
             // Boss Health Bar
             float hpPercent = health / maxHealth;
             setfillstyle(SOLID_FILL, RED);
             bar(position.x, position.y - 15, position.x + size.x * hpPercent, position.y - 10);
        } else {
            bar(position.x, position.y, position.x + size.x, position.y + size.y);
        }
    }
};

#endif
