#ifndef ENTITY_H
#define ENTITY_H

#include "GameObject.h"

class Entity : public GameObject {
public:
    float health;
    float maxHealth;
    float speed;
    float damage;

    Entity(float x, float y, float w, float h, int c, float hp, float spd, float dmg)
        : GameObject(x, y, w, h, c), health(hp), maxHealth(hp), speed(spd), damage(dmg) {}

    virtual void takeDamage(float amount) {
        health -= amount;
        if (health < 0) health = 0;
    }

    bool isDead() const {
        return health <= 0;
    }
};

#endif
