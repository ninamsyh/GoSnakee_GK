#ifndef STATE_H
#define STATE_H

#include <vector>

struct GridPos {
    int x;
    int z;
};

struct GameState {
    // Ukuran arena (petak dari -boardHalfSize sampai +boardHalfSize)
    int boardHalfSize = 7;

    // Kamera orbit 3D
    float camYaw = 0.0f;
    float camPitch = 42.0f;
    float camDistance = 21.0f;

    // Interaksi mouse untuk memutar kamera
    int lastMouseX = 0;
    int lastMouseY = 0;
    bool isDragging = false;

    // Gerak grid ular klasik
    int dirX = 1;
    int dirZ = 0;
    int nextDirX = 1;
    int nextDirZ = 0;
    float moveTimer = 0.0f;
    float stepInterval = 0.16f; // kecepatan gerak per petak (detik)

    // Segmen tubuh ular (indeks 0 = kepala)
    std::vector<GridPos> snake;

    // Makanan / target & status permainan
    GridPos food = {3, -2};
    int score = 0;
    bool gameOver = false;
    bool paused = false;
    bool showAxes = false;
    float animTime = 0.0f;
};

void resetGame(GameState& state);

#endif