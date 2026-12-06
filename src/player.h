#pragma once

#include "raylib.h"

struct Player {
    Camera3D camera{};
    float yaw = 0.0f;
    float pitch = 0.0f;
    float walkSpeed = 4.0f;
    float sprintSpeed = 7.0f;
    bool flashlightOn = true;
};

void InitializePlayer(Player& player);
void UpdatePlayer(Player& player, float deltaTime);
