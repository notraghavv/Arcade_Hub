#include <raylib.h>
#include <raymath.h>

// ---------- CONFIG ----------
const int cellSize  = 30;
const int cellCount = 20;
const int offset    = 50;

const int screenWidth  = cellSize * cellCount + 2 * offset;
const int screenHeight = cellSize * cellCount + 2 * offset;

// ---------- ENUM ----------
enum GameState { START, PLAYING, GAME_OVER };

// ============================================================
// POLYMORPHISM — Fruit base class
// ============================================================
class Fruit {
public:
    Vector2 position;
    int value;

    virtual void Draw() = 0;
    virtual ~Fruit() {}
};

class Apple : public Fruit {
public:
    Apple() { value = 1; }
    void Draw() override {
        float cx = offset + position.x * cellSize + cellSize / 2;
        float cy = offset + position.y * cellSize + cellSize / 2;
        DrawCircle(cx, cy, cellSize / 2.5f, RED);
    }
};

class Banana : public Fruit {
public:
    Banana() { value = 3; }
    void Draw() override {
        float cx = offset + position.x * cellSize + cellSize / 2;
        float cy = offset + position.y * cellSize + cellSize / 2;
        DrawEllipse(cx, cy, cellSize / 2.5f, cellSize / 4, YELLOW);
    }
};

class Grape : public Fruit {
public:
    Grape() { value = 5; }
    void Draw() override {
        float cx = offset + position.x * cellSize + cellSize / 2;
        float cy = offset + position.y * cellSize + cellSize / 2;
        DrawCircle(cx - 4, cy + 4, 6, PURPLE);
        DrawCircle(cx + 4, cy + 4, 6, PURPLE);
        DrawCircle(cx,     cy - 4, 6, PURPLE);
    }
};

// ============================================================
// ENCAPSULATION — Snake
// ============================================================
class Snake {
private:
    Vector2 body[500];
    int     length;
    Vector2 direction;
    bool    addSegment;

public:
    void Init() {
        body[0] = {6, 9};
        body[1] = {5, 9};
        body[2] = {4, 9};
        length      = 3;
        direction   = {1, 0};
        addSegment  = false;
    }

    void Update() {
        for (int i = length; i > 0; i--) body[i] = body[i - 1];
        body[0] = Vector2Add(body[0], direction);
        if (addSegment) { length++; addSegment = false; }
    }

    void Draw() {
        for (int i = 0; i < length; i++)
            DrawRectangle(offset + body[i].x * cellSize,
                          offset + body[i].y * cellSize,
                          cellSize, cellSize, DARKGREEN);
    }

    void    SetDirection(Vector2 dir) { direction = dir; }
    Vector2 GetHead()                 { return body[0]; }
    void    Grow()                    { addSegment = true; }

    bool IsOnBody(Vector2 pos) {
        for (int i = 0; i < length; i++)
            if (Vector2Equals(pos, body[i])) return true;
        return false;
    }

    bool CheckSelfCollision() {
        for (int i = 1; i < length; i++)
            if (Vector2Equals(body[0], body[i])) return true;
        return false;
    }

    bool CheckWallCollision() {
        return (body[0].x < 0 || body[0].y < 0 ||
                body[0].x >= cellCount || body[0].y >= cellCount);
    }
};

// ============================================================
// CONTROLLER — Game
// ============================================================
class Game {
private:
    Snake      snake;
    Fruit*     food;
    int        score;
    GameState  state;
    double     lastUpdateTime;

    void SpawnFood() {
        delete food;
        int r = GetRandomValue(0, 2);
        if      (r == 0) food = new Apple();
        else if (r == 1) food = new Banana();
        else             food = new Grape();

        do {
            food->position = { (float)GetRandomValue(0, cellCount - 1),
                               (float)GetRandomValue(0, cellCount - 1) };
        } while (snake.IsOnBody(food->position));
    }

    bool eventTriggered() {
        double t = GetTime();
        if (t - lastUpdateTime >= 0.15) { lastUpdateTime = t; return true; }
        return false;
    }

public:
    Game() : food(nullptr), score(0), state(START), lastUpdateTime(0) {
        snake.Init();
        SpawnFood();
    }

    ~Game() { delete food; }

    void Reset() {
        snake.Init();
        score = 0;
        SpawnFood();
    }

    void HandleInput() {
        if (state == PLAYING) {
            if (IsKeyPressed(KEY_UP))    snake.SetDirection({0, -1});
            if (IsKeyPressed(KEY_DOWN))  snake.SetDirection({0,  1});
            if (IsKeyPressed(KEY_LEFT))  snake.SetDirection({-1, 0});
            if (IsKeyPressed(KEY_RIGHT)) snake.SetDirection({1,  0});
        }
        if (IsKeyPressed(KEY_ENTER) && (state == START || state == GAME_OVER)) {
            Reset();
            state = PLAYING;
        }
    }

    void Update() {
        if (state != PLAYING) return;
        if (!eventTriggered()) return;

        snake.Update();

        if (Vector2Equals(snake.GetHead(), food->position)) {
            snake.Grow();
            score += food->value;
            SpawnFood();
        }

        if (snake.CheckWallCollision() || snake.CheckSelfCollision())
            state = GAME_OVER;
    }

    void Draw() {
        if (state == START) {
            DrawText("SNAKE GAME",  screenWidth / 2 - 120, 200, 40, DARKGREEN);
            DrawText("Press ENTER", screenWidth / 2 - 100, 260, 25, DARKGREEN);
            return;
        }

        snake.Draw();
        food->Draw();
        DrawText(TextFormat("Score: %d", score), offset, 20, 30, DARKGREEN);

        if (state == GAME_OVER) {
            DrawText("GAME OVER",   screenWidth / 2 - 120, 200, 40, RED);
            DrawText("Press ENTER", screenWidth / 2 - 100, 260, 25, DARKGREEN);
        }
    }
};

// ============================================================
// ENTRY POINT (called from main.cpp hub)
// ============================================================
void RunSnake() {
    Game game;

    while (!WindowShouldClose()) {
        game.HandleInput();
        game.Update();

        BeginDrawing();
        ClearBackground({173, 204, 96, 255});
        game.Draw();
        EndDrawing();
    }
}