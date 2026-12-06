#include "world.h"

namespace {
void DrawHouse(Vector3 position, Color wallColor, float width, float height, float depth) {
    DrawCube({position.x, height * 0.5f, position.z}, width, height, depth, wallColor);
    DrawCubeWires({position.x, height * 0.5f, position.z}, width, height, depth,
                  {45, 35, 30, 255});

    // Flat roof and a dark doorway.
    DrawCube({position.x, height + 0.12f, position.z}, width + 0.25f, 0.24f,
             depth + 0.25f, {75, 53, 39, 255});
    DrawCube({position.x, 1.0f, position.z + depth * 0.501f},
             0.9f, 2.0f, 0.06f, {20, 16, 15, 255});
}

void DrawTorch(Vector3 position) {
    DrawCylinder({position.x, 1.7f, position.z}, 0.08f, 0.06f, 2.8f, 6,
                 {75, 49, 31, 255});
    DrawSphere({position.x, 3.15f, position.z}, 0.22f, {255, 135, 45, 255});
    DrawSphere({position.x, 3.15f, position.z}, 0.38f, Fade(ORANGE, 0.16f));
}
}

Vector3 GetTombDoorPosition() {
    return {0.0f, 1.0f, -25.0f};
}

void DrawVillageWorld() {
    // Dusty ground.
    DrawPlane({0.0f, 0.0f, -5.0f}, {60.0f, 60.0f}, {73, 62, 48, 255});
    DrawGrid(60, 1.0f);

    // A simple dirt road leading to the tomb.
    DrawCube({0.0f, 0.015f, -13.0f}, 7.0f, 0.03f, 38.0f, {91, 74, 54, 255});

    // Low-poly mud-brick houses.
    DrawHouse({-9.0f, 0.0f, -3.0f}, {105, 78, 55, 255}, 7.0f, 4.0f, 6.0f);
    DrawHouse({9.0f, 0.0f, -6.0f}, {94, 70, 51, 255}, 7.0f, 4.5f, 7.0f);
    DrawHouse({-10.0f, 0.0f, -17.0f}, {112, 83, 58, 255}, 6.0f, 3.8f, 6.0f);
    DrawHouse({10.0f, 0.0f, -20.0f}, {99, 72, 51, 255}, 6.0f, 4.0f, 6.0f);

    // Tomb entrance at the end of the road.
    DrawCube({0.0f, 2.2f, -27.0f}, 8.0f, 4.4f, 2.0f, {75, 67, 55, 255});
    DrawCube({0.0f, 1.6f, -25.92f}, 2.3f, 3.2f, 0.12f, {15, 13, 12, 255});
    DrawCubeWires({0.0f, 2.2f, -25.9f}, 3.0f, 3.8f, 0.2f, GOLD);

    DrawTorch({-3.5f, 0.0f, -12.0f});
    DrawTorch({3.5f, 0.0f, -20.0f});

    // Sparse dead trees for silhouette and atmosphere.
    DrawCylinder({-15.0f, 2.0f, -11.0f}, 0.25f, 0.18f, 4.0f, 5, {49, 39, 31, 255});
    DrawCylinder({14.0f, 2.4f, -15.0f}, 0.22f, 0.15f, 4.8f, 5, {48, 37, 29, 255});
}
