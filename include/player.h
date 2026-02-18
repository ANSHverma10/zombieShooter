#ifndef PLAYER_H
#define PLAYER_H

#include "Entity.h"
#include <windows.h>

class Player : public Entity {
public:
    Player(float x, float y) : Entity(x, y, 30, 30, BLUE, 100, 200, 10) {} // Speed adapted for delta time

    void update(float deltaTime) override {
        if (GetAsyncKeyState('W') & 0x8000) position.y -= speed * deltaTime;
        if (GetAsyncKeyState('S') & 0x8000) position.y += speed * deltaTime;
        if (GetAsyncKeyState('A') & 0x8000) position.x -= speed * deltaTime;
        if (GetAsyncKeyState('D') & 0x8000) position.x += speed * deltaTime;

        // Bounds checking
        if (position.x < 0) position.x = 0;
        if (position.y < 0) position.y = 0;
        if (position.x > 800 - size.x) position.x = 800 - size.x;
        if (position.y > 600 - size.y) position.y = 600 - size.y;
    }

    void draw() override {
        setcolor(color);
        setfillstyle(SOLID_FILL, color);
        bar(position.x, position.y, position.x + size.x, position.y + size.y);
        
        // Draw gun barrel to indicate direction (simple visual for now)
        line(position.x + size.x/2, position.y + size.y/2, position.x + size.x/2, position.y - 10);
    }
};

#endif
