#include "scene.h"
#include "primitives.h"
#include <GL/freeglut.h>
#include <cmath>
#include <cstdlib>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static bool isOccupiedBySnake(const GameState& state, int gx, int gz) {
    for (const auto& seg : state.snake) {
        if (seg.x == gx && seg.z == gz) return true;
    }
    return false;
}

static void spawnFood(GameState& state) {
    int h = state.boardHalfSize;
    for (int attempt = 0; attempt < 200; ++attempt) {
        int rx = (std::rand() % (h * 2 + 1)) - h;
        int rz = (std::rand() % (h * 2 + 1)) - h;
        if (!isOccupiedBySnake(state, rx, rz)) {
            state.food = {rx, rz};
            return;
        }
    }
}

void resetGame(GameState& state) {
    state.dirX = 1;
    state.dirZ = 0;
    state.nextDirX = 1;
    state.nextDirZ = 0;
    state.moveTimer = 0.0f;
    state.stepInterval = 0.16f;
    state.score = 0;
    state.gameOver = false;
    state.paused = false;

    state.snake.clear();
    state.snake.push_back({-1, 0});
    state.snake.push_back({-2, 0});
    state.snake.push_back({-3, 0});

    spawnFood(state);
}

void initSceneLighting() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    GLfloat light0Pos[]  = { 6.0f, 16.0f, 10.0f, 1.0f };
    GLfloat light0Amb[]  = { 0.28f, 0.30f, 0.34f, 1.0f };
    GLfloat light0Diff[] = { 0.85f, 0.85f, 0.88f, 1.0f };

    glLightfv(GL_LIGHT0, GL_POSITION, light0Pos);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light0Amb);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light0Diff);

    GLfloat light1Pos[]  = { -8.0f, 9.0f, -8.0f, 1.0f };
    GLfloat light1Diff[] = { 0.35f, 0.42f, 0.55f, 1.0f };
    glLightfv(GL_LIGHT1, GL_POSITION, light1Pos);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, light1Diff);
}

void setupSceneCamera(const GameState& state) {
    float radYaw   = state.camYaw * static_cast<float>(M_PI) / 180.0f;
    float radPitch = state.camPitch * static_cast<float>(M_PI) / 180.0f;

    float cx = state.camDistance * std::cos(radPitch) * std::sin(radYaw);
    float cy = state.camDistance * std::sin(radPitch);
    float cz = state.camDistance * std::cos(radPitch) * std::cos(radYaw);

    gluLookAt(cx, cy, cz,
              0.0, 0.0, 0.0,
              0.0, 1.0, 0.0);
}

void updateSnakeGame(GameState& state, float dt) {
    state.animTime += dt;
    if (state.paused || state.gameOver) return;

    state.moveTimer += dt;
    if (state.moveTimer < state.stepInterval) return;
    state.moveTimer -= state.stepInterval;

    // Terapkan arah yang sudah divalidasi (mencegah putar balik 180 derajat langsung)
    state.dirX = state.nextDirX;
    state.dirZ = state.nextDirZ;

    GridPos currentHead = state.snake.front();
    GridPos nextHead = {currentHead.x + state.dirX, currentHead.z + state.dirZ};

    // Cek tabrakan dengan dinding arena
    int h = state.boardHalfSize;
    if (nextHead.x < -h || nextHead.x > h || nextHead.z < -h || nextHead.z > h) {
        state.gameOver = true;
        return;
    }

    bool willEat = (nextHead.x == state.food.x && nextHead.z == state.food.z);

    // Jika tidak makan, ekor terakhir akan bergeser sehingga aman ditempati kepala
    size_t checkLimit = willEat ? state.snake.size() : state.snake.size() - 1;
    for (size_t i = 0; i < checkLimit; ++i) {
        if (state.snake[i].x == nextHead.x && state.snake[i].z == nextHead.z) {
            state.gameOver = true;
            return;
        }
    }

    // Geser badan ular
    state.snake.insert(state.snake.begin(), nextHead);
    if (willEat) {
        state.score += 10;
        if (state.stepInterval > 0.08f) {
            state.stepInterval -= 0.004f;
        }
        spawnFood(state);
    } else {
        state.snake.pop_back();
    }
}

void renderSnakeScene(const GameState& state) {
    if (state.gameOver) {
        glClearColor(0.18f, 0.07f, 0.09f, 1.0f);
    } else {
        glClearColor(0.06f, 0.08f, 0.12f, 1.0f);
    }
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    setupSceneCamera(state);

    drawCheckerBoard(state.boardHalfSize, 1.0f);
    drawArenaWalls(state.boardHalfSize, 1.0f);
    if (state.showAxes) {
        drawAxes(4.0f);
    }

    // Gambar buah/target
    float spin = state.animTime * 110.0f;
    float bob  = 0.08f * std::sin(state.animTime * 4.5f);
    drawFoodItem(static_cast<float>(state.food.x), 0.42f,
                 static_cast<float>(state.food.z), spin, bob);

    // Gambar tubuh dan kepala ular
    for (size_t i = 0; i < state.snake.size(); ++i) {
        bool isHead = (i == 0);
        float taper = 1.0f - (static_cast<float>(i) / static_cast<float>(state.snake.size() + 6)) * 0.25f;
        float segSize = isHead ? 0.88f : (0.82f * taper);
        drawSnakeSegment(static_cast<float>(state.snake[i].x),
                         segSize * 0.44f,
                         static_cast<float>(state.snake[i].z),
                         segSize, isHead, state.dirX, state.dirZ, state.animTime);
    }

    glutSwapBuffers();
}