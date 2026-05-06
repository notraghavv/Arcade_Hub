#include "raylib.h"

// Forward declarations — implemented in snake.cpp and space.cpp
void RunSnake();
void RunSpace();

// ── Credits screen ────────────────────────────────────────────
static void ShowCredits() {
    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_ESCAPE)) break;

        BeginDrawing();
        ClearBackground({10, 10, 30, 255});

        DrawText("CREDITS", 800 / 2 - MeasureText("CREDITS", 50) / 2, 80, 50, GOLD);

        const char* names[] = { "RAGHAV PATHAK", "SHRA-ONE GAYAL", "SHAW-RIA SHAWARMA", "PRONOB META" };
        for (int i = 0; i < 4; i++)
            DrawText(names[i], 800 / 2 - MeasureText(names[i], 28) / 2, 220 + i * 50, 28, WHITE);

        DrawText("ESC - Back", 800 / 2 - MeasureText("ESC - Back", 18) / 2, 540, 18, DARKGRAY);

        EndDrawing();
    }
}

// ── Main hub ──────────────────────────────────────────────────
int main() {
    InitWindow(800, 600, "Game Hub");
    SetTargetFPS(60);

    const char* options[] = { "Snake Starve", "Space Starve", "Credits", "Exit" };
    const int   COUNT     = 4;
    int         sel       = 0;

    while (!WindowShouldClose()) {

        // ── Navigation ────────────────────────────────────────
        if (IsKeyPressed(KEY_DOWN)) sel = (sel + 1) % COUNT;
        if (IsKeyPressed(KEY_UP))   sel = (sel + COUNT - 1) % COUNT;

        if (IsKeyPressed(KEY_ENTER)) {
            if      (sel == 0) { SetWindowSize(700, 700); RunSnake(); SetWindowSize(800, 600); }
            else if (sel == 1) { RunSpace(); }
            else if (sel == 2) { ShowCredits(); }
            else               { break; }
        }

        // ── Draw ──────────────────────────────────────────────
        BeginDrawing();
        ClearBackground({10, 10, 30, 255});

        DrawText("ARCADE HUB", 800 / 2 - MeasureText("ARCADE HUB", 60) / 2, 90, 60, GOLD);

        for (int i = 0; i < COUNT; i++) {
            Color col = (i == sel) ? GOLD : WHITE;
            int   y   = 240 + i * 70;
            int   x   = 800 / 2 - MeasureText(options[i], 36) / 2;
            if (i == sel) DrawText(">", x - 30, y, 36, GOLD);
            DrawText(options[i], x, y, 36, col);
        }

        DrawText("UP / DOWN  |  ENTER to select", 800 / 2 - MeasureText("UP / DOWN  |  ENTER to select", 18) / 2, 550, 18, DARKGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}