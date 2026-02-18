#include "Game.h"
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <algorithm>

#pragma comment(lib, "winmm.lib")

Game::Game() {
    // Enable double buffering by initializing with valid parameters or handling it manually
    // Standard initwindow might not be enough for true double buffering without flickering
    // We will use handling with swapbuffers if supported, or manual page flipping
    initwindow(800, 600, "2D Zombie Shooter - Remastered", 0, 0, true); 
    
    state = MENU;
    player = new Player(400, 300);
    score = 0;
    currentLevel = 1;
    spawnTimer = 0;
    spawnInterval = 2.0f;
    powerupTimer = 0;
    srand(time(NULL));
}

Game::~Game() {
    closegraph();
    delete player;
    cleanUp();
}

void Game::cleanUp() {
    for (auto z : zombies) delete z;
    for (auto b : bullets) delete b;
    for (auto p : particles) delete p;
    for (auto pu : powerups) delete pu;
    zombies.clear();
    bullets.clear();
    particles.clear();
    powerups.clear();
}

void Game::spawnZombie() {
    float x, y;
    if (rand() % 2 == 0) {
        x = (rand() % 2 == 0) ? -50 : 850;
        y = rand() % 600;
    } else {
        x = rand() % 800;
        y = (rand() % 2 == 0) ? -50 : 650;
    }

    ZombieType type = NORMAL;
    int r = rand() % 100;
    if (currentLevel >= 2 && r < 20) type = FAST;
    if (currentLevel >= 3 && r > 90) type = TANK;
    if (currentLevel == 5 && zombies.size() == 0 && score > 1000) type = BOSS; 

    zombies.push_back(new Zombie(x, y, type));
}

void Game::spawnPowerUp() {
    float x = 50 + rand() % 700;
    float y = 50 + rand() % 500;
    PowerUpType type = (rand() % 2 == 0) ? HEALTH_PACK : SPEED_BOOST;
    powerups.push_back(new PowerUp(x, y, type));
}

void Game::handleInput(float deltaTime) {
    if (state != PLAYING) return;

    player->update(deltaTime);

    static float shootTimer = 0;
    shootTimer -= deltaTime;
    if ((GetAsyncKeyState(VK_SPACE) & 0x8000) && shootTimer <= 0) {
        bullets.push_back(new Bullet(player->position.x + player->size.x/2 - 2, player->position.y, Vector2(0, -1)));
        shootTimer = 0.2f;
        PlaySound(TEXT("sounds/shoot.wav"), NULL, SND_ASYNC); 
    }
}

void Game::updateEntities(float deltaTime) {
    spawnTimer += deltaTime;
    if (spawnTimer >= spawnInterval) {
        spawnZombie();
        spawnTimer = 0;
        if (spawnInterval > 0.5f) spawnInterval -= 0.01f; // Difficulty ramp
    }

    powerupTimer += deltaTime;
    if (powerupTimer >= 15.0f) { // Powerup every 15s
        spawnPowerUp();
        powerupTimer = 0;
    }
    
    // Level Progression Logic
    if (currentLevel == 1 && score >= 100) currentLevel = 2;
    else if (currentLevel == 2 && score >= 300) currentLevel = 3;
    else if (currentLevel == 3 && score >= 600) currentLevel = 4;
    else if (currentLevel == 4 && score >= 1000) currentLevel = 5;

    // Update Zombies
    for (auto it = zombies.begin(); it != zombies.end();) {
        (*it)->update(deltaTime, player->position);
        if ((*it)->isDead()) {
             for(int i=0; i<8; i++) {
                 Vector2 vel((rand()%20 - 10)*15, (rand()%20 - 10)*15);
                 particles.push_back(new Particle((*it)->position.x, (*it)->position.y, vel, RED, 0.6f));
             }
             score += 10;
             if ((*it)->type == BOSS) {
                 score += 500;
                 state = VICTORY;
             }
             delete *it;
             it = zombies.erase(it);
        } else {
            ++it;
        }
    }

    // Update Bullets
    for (auto it = bullets.begin(); it != bullets.end();) {
        (*it)->update(deltaTime);
        if (!(*it)->active) {
            delete *it;
            it = bullets.erase(it);
        } else {
            ++it;
        }
    }
    
    // Update Particles
    for (auto it = particles.begin(); it != particles.end();) {
        (*it)->update(deltaTime);
        if (!(*it)->active) {
            delete *it;
            it = particles.erase(it);
        } else {
            ++it;
        }
    }

    // Update PowerUps
    for (auto it = powerups.begin(); it != powerups.end();) {
        (*it)->update(deltaTime);
        if (!(*it)->active) {
            delete *it;
            it = powerups.erase(it);
        } else {
            ++it;
        }
    }
}

void Game::checkCollisions() {
    // Bullet - Zombie
    for (auto b : bullets) {
        if (!b->active) continue;
        for (auto z : zombies) {
             if (b->checkCollision(*z)) {
                 z->takeDamage(20); 
                 b->active = false;
                 particles.push_back(new Particle(z->position.x, z->position.y, Vector2(0,0), RED, 0.2f));
                 break;
             }
        }
    }

    // Zombie - Player
    for (auto z : zombies) {
        if (z->checkCircleCollision(Vector2(player->position.x + player->size.x/2, player->position.y + player->size.y/2), 20)) {
             player->takeDamage(z->damage * 0.016f);
        }
    }
    
    // Player - PowerUp
    for (auto it = powerups.begin(); it != powerups.end();) {
        if ((*it)->checkCollision(*player)) {
            if ((*it)->type == HEALTH_PACK) {
                player->health += 50;
                if (player->health > player->maxHealth) player->health = player->maxHealth;
            } else if ((*it)->type == SPEED_BOOST) {
                player->speed += 50; // Temporary boost logic could be better, but this is permanent for now
            }
            delete *it;
            it = powerups.erase(it);
        } else {
            ++it;
        }
    }
    
    if (player->isDead()) {
        state = GAME_OVER;
        PlaySound(TEXT("sounds/game_over.wav"), NULL, SND_ASYNC);
    }
}


void Game::drawHUD() {
    char scoreStr[32];
    sprintf(scoreStr, "Score: %d", score);
    drawText(10, 10, scoreStr, 2);

    char levelStr[32];
    sprintf(levelStr, "Level: %d", currentLevel);
    drawText(680, 10, levelStr, 2);

    setcolor(WHITE);
    rectangle(10, 40, 210, 60);
    setfillstyle(SOLID_FILL, GREEN);
    float hpPercent = player->health / player->maxHealth;
    if(hpPercent < 0) hpPercent = 0;
    bar(12, 42, 12 + 196 * hpPercent, 58);
}

void Game::drawText(int x, int y, const char* text, int size, int color) {
    setcolor(color);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, size);
    outtextxy(x, y, (char*)text);
}

void Game::run() {
    DWORD lastTime = GetTickCount();
    
    // Double buffering setup
    int page = 0;
    
    while(true) {
        DWORD now = GetTickCount();
        float deltaTime = (now - lastTime) / 1000.0f;
        lastTime = now;
        
        if (deltaTime > 0.1f) deltaTime = 0.1f; 

        setactivepage(page);
        cleardevice();

    // Draw Background (Grid)
    setcolor(COLOR(20, 20, 20)); // Very dark grey
    for (int x = 0; x <= 800; x += 50) line(x, 0, x, 600);
    for (int y = 0; y <= 600; y += 50) line(0, y, 800, y);

    if (state == MENU) {
        settextjustify(CENTER_TEXT, TOP_TEXT); // Center text
        
        drawText(400, 80, "ZOMBIE SHOOTER", 5, RED);
        
        drawText(400, 200, "--- CONTROLS ---", 3, YELLOW);
        drawText(400, 240, "[W, A, S, D] Move  |  [SPACE] Shoot", 1, WHITE);
        drawText(400, 265, "[P] Pause  |  [ESC] Exit", 1, WHITE);

        drawText(400, 320, "--- OBJECTIVE ---", 3, YELLOW);
        drawText(400, 360, "Survive waves of zombies.", 1, WHITE);
        drawText(400, 385, "Defeat the BOSS at Level 5 to WIN!", 1, WHITE);

        drawText(400, 500, "Press ENTER to Start", 3, GREEN);
        
        settextjustify(LEFT_TEXT, TOP_TEXT); // Reset for HUD

        if (GetAsyncKeyState(VK_RETURN) & 0x8000) {
            state = PLAYING;
            cleanUp();
            player->health = player->maxHealth;
            score = 0;
            currentLevel = 1;
        }
    } else if (state == PLAYING) {
        handleInput(deltaTime);
        updateEntities(deltaTime);
        checkCollisions();

        player->draw();
        
        // Muzzle Flash
        static float flashTimer = 0;
        if (GetAsyncKeyState(VK_SPACE) & 0x8000) flashTimer = 0.05f;
        if (flashTimer > 0) {
            setcolor(YELLOW);
            setfillstyle(SOLID_FILL, YELLOW);
            fillellipse(player->position.x + player->size.x/2, player->position.y - 10, 5, 10);
            flashTimer -= deltaTime;
        }

        for(auto b : bullets) b->draw();
            for(auto z : zombies) z->draw();
            for(auto p : particles) p->draw();
            for(auto pu : powerups) pu->draw();
            
            drawHUD();

            if (GetAsyncKeyState('P') & 0x8000) state = PAUSED;

        } else if (state == PAUSED) {
            drawText(350, 250, "PAUSED", 4, YELLOW);
            if (GetAsyncKeyState('R') & 0x8000) state = PLAYING;
        } else if (state == GAME_OVER) {
            drawText(280, 250, "GAME OVER", 4, RED);
            char scoreMsg[50];
            sprintf(scoreMsg, "Final Score: %d", score);
            drawText(300, 350, scoreMsg, 2);
            drawText(250, 450, "Press ENTER to Restart", 2, WHITE);
             if (GetAsyncKeyState(VK_RETURN) & 0x8000) {
                state = MENU;
            }
        } else if (state == VICTORY) { // Added Victory Screen
             drawText(280, 250, "VICTORY!", 4, GREEN);
             char scoreMsg[50];
             sprintf(scoreMsg, "Final Score: %d", score);
             drawText(300, 350, scoreMsg, 2);
             drawText(250, 450, "Press ENTER to Restart", 2, WHITE);
             if (GetAsyncKeyState(VK_RETURN) & 0x8000) {
                state = MENU;
             }
        }

        setvisualpage(page);
        page = 1 - page;
        
        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) break;

        delay(10); 
    }
}
