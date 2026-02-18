#ifndef GAME_H
#define GAME_H

#include <vector>
#include <string>
#include <graphics.h>
#include "Player.h"
#include "Zombie.h"
#include "Bullet.h"
#include "Particle.h"
#include "PowerUp.h"

enum GameState { MENU, PLAYING, PAUSED, GAME_OVER, VICTORY };

class Game {
private:
    Player* player;
    std::vector<Zombie*> zombies;
    std::vector<Bullet*> bullets;
    std::vector<Particle*> particles;
    std::vector<PowerUp*> powerups;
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
