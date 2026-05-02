#ifndef GAME_H
#define GAME_H

#include <graphics.h>
#include "Player.h"
#include "Zombie.h"
#include "Bullet.h"
#include "Particle.h"
#include "PowerUp.h"

#define MAX_ZOMBIES 50
#define MAX_BULLETS 30
#define MAX_PARTICLES 100
#define MAX_POWERUPS 5

enum GameState { MENU, PLAYING, PAUSED, GAME_OVER, VICTORY };

class Game {
private:
    Player* player;
    
    Zombie* zombies[MAX_ZOMBIES];
    int zombieCount;
    
    Bullet* bullets[MAX_BULLETS];
    int bulletCount;
    
    Particle* particles[MAX_PARTICLES];
    int particleCount;
    
    PowerUp* powerups[MAX_POWERUPS];
    int powerupCount;

    GameState state;

    int score;
    int currentLevel;
    float spawnTimer;
    float spawnInterval;
    float powerupTimer;
    
    // UI helpers
    void drawText(int x, int y, const char* text, int size = 1, int color = WHITE);
    void drawHUD();
    
    // Game Logic
    void spawnZombie();
    void spawnPowerUp();
    void handleInput(float deltaTime);
    void updateEntities(float deltaTime);
    void checkCollisions();
    void cleanUp();

public:
    Game();
    ~Game();

    void run();
};

#endif
