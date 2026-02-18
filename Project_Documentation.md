# Zombie Shooter Game - Project Documentation

## 1. Game Overview
This project is a 2D Zombie Shooter game developed in C++ using the `WinBGI` (graphics.h) library. The game features a player surviving infinite waves of zombies, upgrading their skills, and defeating a final boss.

### Key Features:
*   **Player Controller**: Smooth 8-directional movement using WASD and shooting mechanics.
*   **Enemy AI**: Three types of zombies (Normal, Fast, Tank) with pathfinding (chasing behavior).
*   **Boss Fight**: A challenging Boss Zombie appears at Level 5.
*   **Power-Ups**: Randomly spawning Health packs and Speed boosts.
*   **Visuals**: Particle systems for blood/explosions, muzzle flashes, and a grid background.
*   **Audio**: Sound effects for shooting, game over, and victory.

---

## 2. DSA Concepts Used (Data Structures & Algorithms)

### A. Dynamic Arrays (`std::vector`)
*   **Usage**: Used to manage lists of active game objects: `zombies`, `bullets`, `particles`, and `powerups`.
*   **Why?**: 
    *   The number of bullets or zombies varies constantly during gameplay.
    *   `std::vector` allows efficient O(1) random access and dynamic resizing (pushing/popping elements).
    *   **Memory Management**: We iterate through these vectors every frame to update objects and delete inactive ones to prevent memory leaks.

### B. Object-Oriented Programming (OOP) & Inheritance
*   **Structure**: 
    *   `GameObject` (Base Class): Contains Position `(x,y)`, Size, and Color.
    *   `Entity` (Inherits GameObject): Adds Health, Speed, and Damage stats.
    *   `Player`, `Zombie`, `Bullet`, `Particle` (Derived Classes): Specific implementations.
*   **Why?**: Allows polymorphism. We can store different types of objects and call their unique `update()` and `draw()` methods efficiently.

### C. Vector Mathematics (Geometry)
*   **Usage**: Movement and Aiming.
*   **Concept**: 
    *   **Position**: Represented as a Vector2 `(x, y)`.
    *   **Direction**: To make a zombie chase the player, we calculate the vector difference: `Direction = PlayerPos - ZombiePos`.
    *   **Normalization**: We normalize this vector (make length = 1) to get a pure direction, then multiply by `Speed * DeltaTime` to move the zombie.

### D. Collision Detection Algorithms
*   **AABB (Axis-Aligned Bounding Box)**:
    *   Used for checking if a `Bullet` hits a `Zombie`.
    *   *Logic*: Checks if the rectangles of the two objects overlap on both X and Y axes.
    *   *Complexity*: O(1) per check.
*   **Euclidean Distance (Circle Collision)**:
    *   Used for `Zombie` attacking `Player`.
    *   *Logic*: Calculates distance `sqrt((x2-x1)^2 + (y2-y1)^2)`. If distance < radius, it's a hit.
    *   *Why?**: Smoother than box collision for character-to-character interaction.

### E. Finite State Machine (FSM)
*   **Usage**: Managing Game States.
*   **States**: `MENU` -> `PLAYING` -> `PAUSED` -> `GAME_OVER` / `VICTORY`.
*   **Logic**: A simple switch/if-else structure controls which logic runs (e.g., don't update zombies while paused).

---

## 3. How to Play
1.  **Start**: Run `2DShooter_v2.exe`.
2.  **Controls**:
    *   **Move**: `W`, `A`, `S`, `D`
    *   **Shoot**: `Spacebar`
    *   **Pause**: `P`
    *   **Resume**: `R`
    *   **Exit**: `ESC`
3.  **Objective**: Survive 5 Levels. Kill the **BOSS** at Level 5 to win.

---

## 4. File Structure
*   `main.cpp`: Entry point. Creates the Game instance.
*   `game.cpp`: Manages the main loop, input, and rendering.
*   `include/*.h`: Header files defining the classes (`Player`, `Zombie`, etc).
