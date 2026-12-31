#include <raylib.h>

// Placeholder that shows the raylib build works. Replace with the real view.
int main() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(1024, 640, "TGMapper");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawCircle(GetScreenWidth() / 2, GetScreenHeight() / 2, 40.0F, SKYBLUE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
