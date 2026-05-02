#include "Game.h"
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <cmath>

#ifdef _WIN32
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")
#else
#include <dos.h>
#include <conio.h>
#endif

Game::Game() {
    initwindow(800, 600, "2D Zombie Shooter - Remastered", 0, 0, true); 
    
    state = MENU;
    player = new Player(400, 300);
    score = 0;
    currentLevel = 1;
    spawnTimer = 0;
    spawnInterval = 2.0f;
    powerupTimer = 0;
    
    zombieCount = 0;
    bulletCount = 0;
    particleCount = 0;
    powerupCount = 0;
    
    for(int i=0; i<MAX_ZOMBIES; i++) zombies[i] = NULL;
    for(int i=0; i<MAX_BULLETS; i++) bullets[i] = NULL;
    for(int i=0; i<MAX_PARTICLES; i++) particles[i] = NULL;
    for(int i=0; i<MAX_POWERUPS; i++) powerups[i] = NULL;

    srand(time(NULL));
}

Game::~Game() {
    cleanUp();
    delete player;
    closegraph();
}

void Game::cleanUp() {
    for (int i = 0; i < MAX_ZOMBIES; i++) if(zombies[i]) { delete zombies[i]; zombies[i] = NULL; }
    for (int i = 0; i < MAX_BULLETS; i++) if(bullets[i]) { delete bullets[i]; bullets[i] = NULL; }
    for (int i = 0; i < MAX_PARTICLES; i++) if(particles[i]) { delete particles[i]; particles[i] = NULL; }
    for (int i = 0; i < MAX_POWERUPS; i++) if(powerups[i]) { delete powerups[i]; powerups[i] = NULL; }
    zombieCount = bulletCount = particleCount = powerupCount = 0;
}

void Game::spawnZombie() {
    if (zombieCount >= MAX_ZOMBIES) return;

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
    if (currentLevel == 5 && zombieCount == 0 && score > 1000) type = BOSS; 

    for (int i = 0; i < MAX_ZOMBIES; i++) {
        if (zombies[i] == NULL) {
            zombies[i] = new Zombie(x, y, type);
            zombieCount++;
            break;
        }
    }
}

void Game::spawnPowerUp() {
    if (powerupCount >= MAX_POWERUPS) return;

    float x = 50 + rand() % 700;
    float y = 50 + rand() % 500;
    PowerUpType type = (rand() % 2 == 0) ? HEALTH_PACK : SPEED_BOOST;
    
    for (int i = 0; i < MAX_POWERUPS; i++) {
        if (powerups[i] == NULL) {
            powerups[i] = new PowerUp(x, y, type);
            powerupCount++;
            break;
        }
    }
}

void Game::handleInput(float deltaTime) {
    if (state != PLAYING) return;

    // Player Movement & Shooting
    float dx = 0, dy = 0;
    bool shootKey = false;
    #ifdef _WIN32
    if (GetAsyncKeyState('W') & 0x8000) dy -= player->speed * deltaTime;
    if (GetAsyncKeyState('S') & 0x8000) dy += player->speed * deltaTime;
    if (GetAsyncKeyState('A') & 0x8000) dx -= player->speed * deltaTime;
    if (GetAsyncKeyState('D') & 0x8000) dx += player->speed * deltaTime;
    shootKey = (GetAsyncKeyState(VK_SPACE) & 0x8000);
    #else
    if (kbhit()) {
        char key = getch();
        if (key == 'w') dy -= player->speed * deltaTime * 10;
        if (key == 's') dy += player->speed * deltaTime * 10;
        if (key == 'a') dx -= player->speed * deltaTime * 10;
        if (key == 'd') dx += player->speed * deltaTime * 10;
        if (key == ' ') shootKey = true;
    }
    #endif
    player->move(dx, dy);

    static float shootTimer = 0;
    shootTimer -= deltaTime;

    if (shootKey && shootTimer <= 0 && bulletCount < MAX_BULLETS) {
        for (int i = 0; i < MAX_BULLETS; i++) {
            if (bullets[i] == NULL) {
                bullets[i] = new Bullet(player->position.x + player->size.x/2 - 2, player->position.y, Vector2(0, -1));
                bulletCount++;
                break;
            }
        }
        shootTimer = 0.2f;
        #ifdef _WIN32
        PlaySound(TEXT("sounds/shoot.wav"), NULL, SND_ASYNC); 
        #else
        sound(440); delay(10); nosound();
        #endif
    }
}

void Game::updateEntities(float deltaTime) {
    spawnTimer += deltaTime;
    if (spawnTimer >= spawnInterval) {
        spawnZombie();
        spawnTimer = 0;
        if (spawnInterval > 0.5f) spawnInterval -= 0.01f; 
    }

    powerupTimer += deltaTime;
    if (powerupTimer >= 15.0f) { 
        spawnPowerUp();
        powerupTimer = 0;
    }
    
    if (currentLevel == 1 && score >= 100) currentLevel = 2;
    else if (currentLevel == 2 && score >= 300) currentLevel = 3;
    else if (currentLevel == 3 && score >= 600) currentLevel = 4;
    else if (currentLevel == 4 && score >= 1000) currentLevel = 5;

    // Update Zombies
    for (int i = 0; i < MAX_ZOMBIES; i++) {
        if (zombies[i]) {
            zombies[i]->update(deltaTime, player->position);
            if (zombies[i]->isDead()) {
                 // Spawn Death Particles
                 for(int j=0; j<8; j++) {
                     if (particleCount < MAX_PARTICLES) {
                         for (int k = 0; k < MAX_PARTICLES; k++) {
                             if (particles[k] == NULL) {
                                 Vector2 vel((rand()%20 - 10)*15, (rand()%20 - 10)*15);
                                 particles[k] = new Particle(zombies[i]->position.x, zombies[i]->position.y, vel, RED, 0.6f);
                                 particleCount++;
                                 break;
                             }
                         }
                     }
                 }
                 score += 10;
                 if (zombies[i]->type == BOSS) {
                     score += 500;
                     state = VICTORY;
                     #ifdef _WIN32
                     PlaySound(TEXT("sounds/victory.wav"), NULL, SND_ASYNC);
                     #endif
                 }
                 delete zombies[i];
                 zombies[i] = NULL;
                 zombieCount--;
            }
        }
    }

    // Update Bullets
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (bullets[i]) {
            bullets[i]->update(deltaTime);
            if (!bullets[i]->active) {
                delete bullets[i];
                bullets[i] = NULL;
                bulletCount--;
            }
        }
    }
    
    // Update Particles
    for (int i = 0; i < MAX_PARTICLES; i++) {
        if (particles[i]) {
            particles[i]->update(deltaTime);
            if (!particles[i]->active) {
                delete particles[i];
                particles[i] = NULL;
                particleCount--;
            }
        }
    }

    // Update PowerUps
    for (int i = 0; i < MAX_POWERUPS; i++) {
        if (powerups[i]) {
            powerups[i]->update(deltaTime);
            if (!powerups[i]->active) {
                delete powerups[i];
                powerups[i] = NULL;
                powerupCount--;
            }
        }
    }
}

void Game::checkCollisions() {
    // Bullet - Zombie
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (bullets[i] == NULL || !bullets[i]->active) continue;
        for (int j = 0; j < MAX_ZOMBIES; j++) {
             if (zombies[j] && bullets[i]->checkCollision(*zombies[j])) {
                 zombies[j]->takeDamage(20); 
                 bullets[i]->active = false;
                 // Small hit particle
                 for (int k = 0; k < MAX_PARTICLES; k++) {
                     if (particles[k] == NULL) {
                         particles[k] = new Particle(zombies[j]->position.x, zombies[j]->position.y, Vector2(0,0), RED, 0.2f);
                         particleCount++;
                         break;
                     }
                 }
                 break;
             }
        }
    }

    // Zombie - Player
    for (int i = 0; i < MAX_ZOMBIES; i++) {
        if (zombies[i] && zombies[i]->checkCircleCollision(Vector2(player->position.x + player->size.x/2, player->position.y + player->size.y/2), 20)) {
             player->takeDamage(zombies[i]->damage * 0.016f); // Keep 0.016 for balance or use deltaTime
        }
    }
    
    // Player - PowerUp
    for (int i = 0; i < MAX_POWERUPS; i++) {
        if (powerups[i] && powerups[i]->checkCollision(*player)) {
            if (powerups[i]->type == HEALTH_PACK) {
                player->health += 30;
                if (player->health > player->maxHealth) player->health = player->maxHealth;
            } else if (powerups[i]->type == SPEED_BOOST) {
                player->speed += 20; 
            }
            delete powerups[i];
            powerups[i] = NULL;
            powerupCount--;
        }
    }
    
    if (player->isDead()) {
        state = GAME_OVER;
        #ifdef _WIN32
        PlaySound(TEXT("sounds/game_over.wav"), NULL, SND_ASYNC);
        #endif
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
    #ifdef _WIN32
    DWORD lastTime = GetTickCount();
    #else
    clock_t lastTime = clock();
    #endif
    
    int page = 0;
    
    while(true) {
        #ifdef _WIN32
        DWORD now = GetTickCount();
        float deltaTime = (now - lastTime) / 1000.0f;
        lastTime = now;
        #else
        clock_t now = clock();
        float deltaTime = (float)(now - lastTime) / CLK_TCK;
        lastTime = now;
        #endif
        
        if (deltaTime > 0.1f) deltaTime = 0.1f; 

        setactivepage(page);
        cleardevice();

        // Draw Background (Grid)
        setcolor(COLOR(20, 20, 20)); 
        for (int x = 0; x <= 800; x += 50) line(x, 0, x, 600);
        for (int y = 0; y <= 600; y += 50) line(0, y, 800, y);

        if (state == MENU) {
            settextjustify(CENTER_TEXT, TOP_TEXT);
            drawText(400, 80, "ZOMBIE SHOOTER", 5, RED);
            drawText(400, 200, "--- CONTROLS ---", 3, YELLOW);
            drawText(400, 240, "[W, A, S, D] Move  |  [SPACE] Shoot", 1, WHITE);
            drawText(400, 265, "[P] Pause  |  [ESC] Exit", 1, WHITE);
            drawText(400, 320, "--- OBJECTIVE ---", 3, YELLOW);
            drawText(400, 360, "Survive waves of zombies.", 1, WHITE);
            drawText(400, 385, "Defeat the BOSS at Level 5 to WIN!", 1, WHITE);
            drawText(400, 500, "Press ENTER to Start", 3, GREEN);
            settextjustify(LEFT_TEXT, TOP_TEXT);

            #ifdef _WIN32
            if (GetAsyncKeyState(VK_RETURN) & 0x8000) {
            #else
            if (kbhit() && getch() == 13) {
            #endif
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
            
            static float flashTimer = 0;
            #ifdef _WIN32
            if (GetAsyncKeyState(VK_SPACE) & 0x8000) flashTimer = 0.05f;
            #endif
            if (flashTimer > 0) {
                setcolor(YELLOW);
                setfillstyle(SOLID_FILL, YELLOW);
                fillellipse(player->position.x + player->size.x/2, player->position.y - 10, 5, 10);
                flashTimer -= deltaTime;
            }

            for(int i=0; i<MAX_BULLETS; i++) if(bullets[i]) bullets[i]->draw();
            for(int i=0; i<MAX_ZOMBIES; i++) if(zombies[i]) zombies[i]->draw();
            for(int i=0; i<MAX_PARTICLES; i++) if(particles[i]) particles[i]->draw();
            for(int i=0; i<MAX_POWERUPS; i++) if(powerups[i]) powerups[i]->draw();
            
            drawHUD();

            #ifdef _WIN32
            if (GetAsyncKeyState('P') & 0x8000) state = PAUSED;
            #endif
        } else if (state == PAUSED) {
            drawText(350, 250, "PAUSED", 4, YELLOW);
            #ifdef _WIN32
            if (GetAsyncKeyState('R') & 0x8000) state = PLAYING;
            #endif
        } else if (state == GAME_OVER) {
            drawText(280, 250, "GAME OVER", 4, RED);
            char scoreMsg[50];
            sprintf(scoreMsg, "Final Score: %d", score);
            drawText(300, 350, scoreMsg, 2);
            drawText(250, 450, "Press ENTER to Restart", 2, WHITE);
            #ifdef _WIN32
            if (GetAsyncKeyState(VK_RETURN) & 0x8000) state = MENU;
            #endif
        } else if (state == VICTORY) {
             drawText(280, 250, "VICTORY!", 4, GREEN);
             char scoreMsg[50];
             sprintf(scoreMsg, "Final Score: %d", score);
             drawText(300, 350, scoreMsg, 2);
             drawText(250, 450, "Press ENTER to Restart", 2, WHITE);
             #ifdef _WIN32
             if (GetAsyncKeyState(VK_RETURN) & 0x8000) state = MENU;
             #endif
        }

        setvisualpage(page);
        page = 1 - page;
        
        #ifdef _WIN32
        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) break;
        #endif
        delay(10); 
    }
}
