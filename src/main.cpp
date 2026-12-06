#include "player.h"
#include "world.h"

#include "raylib.h"
#include "raymath.h"

#include <cmath>
#include <string>

namespace {
constexpr int kScreenWidth = 1280;
constexpr int kScreenHeight = 720;
constexpr float kInteractDistance = 4.0f;

float DistanceXZ(Vector3 a, Vector3 b) {
    const float dx = a.x - b.x;
    const float dz = a.z - b.z;
    return std::sqrt(dx * dx + dz * dz);
}

void DrawHud(const Player& player, bool nearTomb, bool tombOpened, float elapsed) {
    DrawRectangle(0, 0, GetScreenWidth(), 42, Fade(BLACK, 0.55f));
    DrawText("CURSE OF THE DARK  |  BUILD 0.1", 18, 13, 18, RAYWHITE);
    DrawText(player.flashlightOn ? "FLASHLIGHT: ON [F]" : "FLASHLIGHT: OFF [F]",
             GetScreenWidth() - 245, 13, 16, player.flashlightOn ? GOLD : GRAY);

    // Minimal crosshair.
    const int cx = GetScreenWidth() / 2;
    const int cy = GetScreenHeight() / 2;
    DrawLine(cx - 7, cy, cx + 7, cy, RAYWHITE);
    DrawLine(cx, cy - 7, cx, cy + 7, RAYWHITE);

    DrawRectangle(18, GetScreenHeight() - 72, 330, 52, Fade(BLACK, 0.55f));
    DrawText("WASD Move  |  SHIFT Sprint  |  F Flashlight", 30,
             GetScreenHeight() - 61, 16, RAYWHITE);
    DrawText("E Interact  |  ESC Release Mouse", 30,
             GetScreenHeight() - 39, 15, LIGHTGRAY);

    if (nearTomb && !tombOpened) {
        const char* prompt = "PRESS E TO OPEN THE TOMB";
        const int width = MeasureText(prompt, 22);
        DrawRectangle(cx - width / 2 - 16, cy + 42, width + 32, 42, Fade(BLACK, 0.8f));
        DrawText(prompt, cx - width / 2, cy + 52, 22, GOLD);
    } else if (tombOpened) {
        const char* message = "THE SEAL IS BROKEN... SOMETHING MOVED BELOW.";
        const int width = MeasureText(message, 18);
        DrawRectangle(cx - width / 2 - 12, cy + 42, width + 24, 38, Fade(BLACK, 0.8f));
        DrawText(message, cx - width / 2, cy + 52, 18, ORANGE);
    }

    if (elapsed < 8.0f) {
        const char* intro = "THE VILLAGE HAS BEEN SILENT FOR THREE DAYS.";
        DrawRectangle(0, GetScreenHeight() - 135, GetScreenWidth(), 34, Fade(BLACK, 0.65f));
        DrawText(intro, GetScreenWidth() / 2 - MeasureText(intro, 20) / 2,
                 GetScreenHeight() - 126, 20, RAYWHITE);
    }
}
}

int main() {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(kScreenWidth, kScreenHeight, "CURSE OF THE DARK - Build 0.1");
    SetTargetFPS(60);
    DisableCursor();

    Player player;
    InitializePlayer(player);

    bool tombOpened = false;
    float elapsed = 0.0f;

    while (!WindowShouldClose()) {
        const float deltaTime = GetFrameTime();
        elapsed += deltaTime;

        if (IsKeyPressed(KEY_ESCAPE)) {
            if (IsCursorHidden()) EnableCursor();
            else DisableCursor();
        }
        if (IsKeyPressed(KEY_F)) {
            player.flashlightOn = !player.flashlightOn;
        }

        if (IsCursorHidden()) {
            UpdatePlayer(player, deltaTime);
        }

        const Vector3 tombDoor = GetTombDoorPosition();
        const bool nearTomb = DistanceXZ(player.camera.position, tombDoor) < kInteractDistance;
        if (nearTomb && IsKeyPressed(KEY_E)) {
            tombOpened = true;
        }

        BeginDrawing();
            ClearBackground({12, 13, 18, 255});

            // Low-cost atmospheric sky gradient.
            DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(),
                                   {8, 10, 18, 255}, {49, 43, 37, 255});

            BeginMode3D(player.camera);
                DrawVillageWorld();

                // Flashlight indicator: a subtle visible beam proxy for this first prototype.
                // Real cone lighting and shadows will be implemented with shaders later.
                if (player.flashlightOn) {
                    const Vector3 direction = Vector3Normalize(
                        Vector3Subtract(player.camera.target, player.camera.position));
                    const Vector3 beamEnd = Vector3Add(
                        player.camera.position, Vector3Scale(direction, 7.0f));
                    DrawSphere(beamEnd, 0.12f, Fade({255, 220, 160, 255}, 0.55f));
                }

                if (tombOpened) {
                    DrawSphere({0.0f, 1.2f, -25.0f}, 0.35f, Fade(RED, 0.7f));
                }
            EndMode3D();

            DrawHud(player, nearTomb, tombOpened, elapsed);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
