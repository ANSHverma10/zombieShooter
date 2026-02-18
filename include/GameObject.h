#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include "Vector2.h"
#include <graphics.h>

class GameObject {
public:
    Vector2 position;
    Vector2 size;
    int color;
    bool active;

    GameObject(float x, float y, float width, float height, int c)
        : position(x, y), size(width, height), color(c), active(true) {}

    virtual ~GameObject() {}

    virtual void update(float deltaTime) = 0;
    virtual void draw() = 0;

    // AABB Collision detection
    bool checkCollision(const GameObject& other) const {
        return (position.x < other.position.x + other.size.x &&
                position.x + size.x > other.position.x &&
                position.y < other.position.y + other.size.y &&
                position.y + size.y > other.position.y);
    }
    
    // Circle-Rect Collision (for more precise zombie/player hit)
    bool checkCircleCollision(const Vector2& center, float radius) const {
        float testX = center.x;
        float testY = center.y;
        
        if (center.x < position.x) testX = position.x;
        else if (center.x > position.x + size.x) testX = position.x + size.x;
        
        if (center.y < position.y) testY = position.y;
        else if (center.y > position.y + size.y) testY = position.y + size.y;
        
        float distX = center.x - testX;
        float distY = center.y - testY;
        float distance = std::sqrt((distX * distX) + (distY * distY));
        
        return distance <= radius;
    }
};

#endif
