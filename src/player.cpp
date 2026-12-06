#include "player.h"

#include <algorithm>
#include <cmath>

namespace {
constexpr float kMouseSensitivity = 0.0025f;
constexpr float kMinPitch = -1.45f;
constexpr float kMaxPitch = 1.45f;
}

void InitializePlayer(Player& player) {
    player.camera.position = {0.0f, 1.7f, 8.0f};
    player.camera.target = {0.0f, 1.7f, 7.0f};
    player.camera.up = {0.0f, 1.0f, 0.0f};
    player.camera.fovy = 75.0f;
    player.camera.projection = CAMERA_PERSPECTIVE;
    player.yaw = -1.5708f; // Looking toward negative Z.
    player.pitch = 0.0f;
}

void UpdatePlayer(Player& player, float deltaTime) {
    const Vector2 mouseDelta = GetMouseDelta();
    player.yaw -= mouseDelta.x * kMouseSensitivity;
    player.pitch -= mouseDelta.y * kMouseSensitivity;
    player.pitch = std::clamp(player.pitch, kMinPitch, kMaxPitch);

    const Vector3 forward = {
        std::cos(player.yaw) * std::cos(player.pitch),
        std::sin(player.pitch),
        std::sin(player.yaw) * std::cos(player.pitch)
    };

    const Vector3 flatForward = {std::cos(player.yaw), 0.0f, std::sin(player.yaw)};
    const Vector3 right = {-flatForward.z, 0.0f, flatForward.x};

    Vector3 movement = {0.0f, 0.0f, 0.0f};
    if (IsKeyDown(KEY_W)) {
        movement.x += flatForward.x;
        movement.z += flatForward.z;
    }
    if (IsKeyDown(KEY_S)) {
        movement.x -= flatForward.x;
        movement.z -= flatForward.z;
    }
    if (IsKeyDown(KEY_D)) {
        movement.x += right.x;
        movement.z += right.z;
    }
    if (IsKeyDown(KEY_A)) {
        movement.x -= right.x;
        movement.z -= right.z;
    }

    const float length = std::sqrt(movement.x * movement.x + movement.z * movement.z);
    if (length > 0.0f) {
        movement.x /= length;
        movement.z /= length;
        const float speed = IsKeyDown(KEY_LEFT_SHIFT) ? player.sprintSpeed : player.walkSpeed;
        player.camera.position.x += movement.x * speed * deltaTime;
        player.camera.position.z += movement.z * speed * deltaTime;
    }

    // Prototype world boundary. Proper wall collision comes in a later build.
    player.camera.position.x = std::clamp(player.camera.position.x, -24.0f, 24.0f);
    player.camera.position.z = std::clamp(player.camera.position.z, -32.0f, 18.0f);
    player.camera.position.y = 1.7f;

    player.camera.target = {
        player.camera.position.x + forward.x,
        player.camera.position.y + forward.y,
        player.camera.position.z + forward.z
    };
}
