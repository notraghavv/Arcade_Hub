#include "raylib.h"

// ── Colours tuned for the space background ──────────────────
// Enemy blocks: bright neon so they stand out against dark purple/navy
// Player:       vivid cyan triangle-ish shape
// Bullet:       hot pink / magenta — pops on every part of the bg
// Text:         white with drop-shadow tint for legibility

// ============================================================
//  Enemy hierarchy
// ============================================================
class Enemy {
protected:
    Vector2 position;
    int     hp;
    float   speed;

public:
    Enemy(Vector2 pos, int health, float spd)
        : position(pos), hp(health), speed(spd) {}

    virtual void update() { position.y += speed; }
    virtual void draw()   = 0;

    void takeDamage(int dmg) { hp -= dmg; }
    bool isDead()            { return hp <= 0; }

    Rectangle getRect() { return { position.x, position.y, 40, 40 }; }
    float     getY()    { return position.y; }

    virtual ~Enemy() {}
};

// BasicEnemy — bright orange-red, easy to spot
class BasicEnemy : public Enemy {
public:
    BasicEnemy(Vector2 pos) : Enemy(pos, 1, 1.5f) {}
    void draw() override {
        DrawRectangleV(position, {40, 40}, {255, 80, 0, 255});   // neon orange
        DrawRectangleLinesEx({position.x, position.y, 40, 40}, 2, {255, 180, 0, 255});
    }
};

// TankEnemy — electric blue with HP shown
class TankEnemy : public Enemy {
public:
    TankEnemy(Vector2 pos) : Enemy(pos, 3, 0.8f) {}
    void draw() override {
        DrawRectangleV(position, {40, 40}, {0, 180, 255, 255});  // electric blue
        DrawRectangleLinesEx({position.x, position.y, 40, 40}, 2, {180, 255, 255, 255});
        DrawText(TextFormat("%d", hp), position.x + 13, position.y + 11, 20, BLACK);
    }
};

// ============================================================
//  Player
// ============================================================
class Player {
private:
    Vector2 position;
    float   speed;

public:
    Player() : position({400, 500}), speed(5.0f) {}

    void update() {
        if (IsKeyDown(KEY_LEFT))  position.x -= speed;
        if (IsKeyDown(KEY_RIGHT)) position.x += speed;
        if (position.x < 0)   position.x = 0;
        if (position.x > 760) position.x = 760;
    }

    void draw() {
        // Bright cyan ship body
        DrawRectangleV(position, {40, 20}, {0, 255, 220, 255});
        // Bright white cockpit stripe
        DrawRectangle(position.x + 14, position.y - 8, 12, 10, {220, 255, 255, 255});
    }

    Vector2 getPosition() { return position; }
};

// ============================================================
//  Bullet
// ============================================================
class Bullet {
public:
    Vector2 position;
    float   speed;
    bool    active;

    Bullet() : speed(0), active(false) {}

    void fire(Vector2 pos) { position = pos; speed = -8.0f; active = true; }

    void update() {
        if (active) { position.y += speed; if (position.y < 0) active = false; }
    }

    void draw() {
        if (active) {
            // Hot magenta bullet — visible on every part of the bg
            DrawRectangleV(position, {5, 14}, {255, 50, 200, 255});
            DrawRectangleV({position.x + 1, position.y - 4}, {3, 5}, WHITE);
        }
    }

    Rectangle getRect() { return { position.x, position.y, 5, 14 }; }
};

// ============================================================
//  RunSpace() — entry point called by main.cpp hub
// ============================================================
void RunSpace() {
    const int MAX_BULLETS = 50;
    const int MAX_ENEMIES = 50;

    // Load background
    Texture2D bg = LoadTexture("SPACE.png");

    Player player;
    Bullet bullets[MAX_BULLETS];
    Enemy* enemies[MAX_ENEMIES] = {nullptr};

    float spawnTimer = 0;
    bool  gameOver   = false;

    while (!WindowShouldClose()) {

        if (IsKeyPressed(KEY_ESCAPE)) break;

        if (!gameOver) {
            player.update();

            // shoot
            if (IsKeyPressed(KEY_SPACE)) {
                for (int i = 0; i < MAX_BULLETS; i++) {
                    if (!bullets[i].active) {
                        bullets[i].fire({player.getPosition().x + 18,
                                         player.getPosition().y});
                        break;
                    }
                }
            }

            for (int i = 0; i < MAX_BULLETS; i++) bullets[i].update();

            // spawn
            spawnTimer += GetFrameTime();
            if (spawnTimer > 1.5f) {
                spawnTimer = 0;
                for (int i = 0; i < MAX_ENEMIES; i++) {
                    if (enemies[i] == nullptr) {
                        Vector2 pos = {(float)GetRandomValue(0, 760), 0};
                        enemies[i] = (GetRandomValue(0, 1) == 0)
                                     ? (Enemy*)new BasicEnemy(pos)
                                     : (Enemy*)new TankEnemy(pos);
                        break;
                    }
                }
            }

            // enemy update + game-over check
            for (int i = 0; i < MAX_ENEMIES; i++) {
                if (enemies[i] != nullptr) {
                    enemies[i]->update();
                    if (enemies[i]->getY() + 40 >= player.getPosition().y)
                        gameOver = true;
                }
            }

            // bullet-enemy collision
            for (int i = 0; i < MAX_BULLETS; i++) {
                if (!bullets[i].active) continue;
                for (int j = 0; j < MAX_ENEMIES; j++) {
                    if (enemies[j] != nullptr && !enemies[j]->isDead()) {
                        if (CheckCollisionRecs(bullets[i].getRect(), enemies[j]->getRect())) {
                            enemies[j]->takeDamage(1);
                            bullets[i].active = false;
                        }
                    }
                }
            }

            // remove dead enemies
            for (int i = 0; i < MAX_ENEMIES; i++) {
                if (enemies[i] != nullptr && enemies[i]->isDead()) {
                    delete enemies[i];
                    enemies[i] = nullptr;
                }
            }
        }

        // restart
        if (gameOver && IsKeyPressed(KEY_ENTER)) {
            gameOver = false;
            for (int i = 0; i < MAX_ENEMIES; i++) {
                if (enemies[i] != nullptr) { delete enemies[i]; enemies[i] = nullptr; }
            }
            for (int i = 0; i < MAX_BULLETS; i++) bullets[i].active = false;
            player = Player();
        }

        // ── Draw ────────────────────────────────────────────
        BeginDrawing();

        // Background image stretched to window
        DrawTexturePro(bg,
            {0, 0, (float)bg.width, (float)bg.height},
            {0, 0, 800, 600},
            {0, 0}, 0, WHITE);

        // HUD — semi-transparent dark bar so text is always readable
        DrawRectangle(0, 0, 800, 115, {0, 0, 0, 140});

        // Title + hints with colours that pop
        DrawText("SPACE STARVE",          240, 15, 42, {255, 210, 0, 255});   // gold
        DrawText("SPACE to shoot",         303, 65, 20, {180, 255, 255, 255}); // light cyan
        DrawText("ESC  to return to menu", 271, 90, 18, {160, 160, 200, 255}); // muted lavender

        player.draw();
        for (int i = 0; i < MAX_BULLETS; i++) bullets[i].draw();
        for (int i = 0; i < MAX_ENEMIES; i++)
            if (enemies[i] != nullptr) enemies[i]->draw();

        if (gameOver) {
            // Dark overlay panel
            DrawRectangle(200, 220, 400, 120, {0, 0, 0, 180});
            DrawText("GAME OVER",         272, 238, 48, {255, 60, 60, 255});  // bright red
            DrawText("ENTER to restart",  278, 300, 22, {255, 255, 255, 255});
        }

        EndDrawing();
    }

    // cleanup
    UnloadTexture(bg);
    for (int i = 0; i < MAX_ENEMIES; i++)
        if (enemies[i] != nullptr) { delete enemies[i]; enemies[i] = nullptr; }
}