#include "state.h"
#include "scene.h"
#include <GL/freeglut.h>
#include <cstdio>
#include <cstdlib>
#include <ctime>

static GameState gGame;
static int gPrevTimeMs = 0;

static void queueDirection(int dx, int dz) {
    // Cegah belok langsung 180 derajat ke arah badan sendiri
    if (dx == -gGame.dirX && dz == -gGame.dirZ) return;
    gGame.nextDirX = dx;
    gGame.nextDirZ = dz;
}

void onDisplay() {
    renderSnakeScene(gGame);
}

void onReshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, static_cast<double>(w) / static_cast<double>(h), 0.1, 100.0);

    glMatrixMode(GL_MODELVIEW);
}

void onKeyboard(unsigned char key, int, int) {
    switch (key) {
        case 'w':
        case 'W':
            queueDirection(0, -1);
            break;
        case 's':
        case 'S':
            queueDirection(0, 1);
            break;
        case 'a':
        case 'A':
            queueDirection(-1, 0);
            break;
        case 'd':
        case 'D':
            queueDirection(1, 0);
            break;
        case 'p':
        case 'P':
        case ' ':
            if (!gGame.gameOver) gGame.paused = !gGame.paused;
            break;
        case 'r':
        case 'R':
            resetGame(gGame);
            std::printf("Game diulang! Skor: %d\n", gGame.score);
            break;
        case 'x':
        case 'X':
            gGame.showAxes = !gGame.showAxes;
            break;
        case '+':
        case '=':
            gGame.camDistance -= 1.5f;
            if (gGame.camDistance < 10.0f) gGame.camDistance = 10.0f;
            break;
        case '-':
        case '_':
            gGame.camDistance += 1.5f;
            if (gGame.camDistance > 36.0f) gGame.camDistance = 36.0f;
            break;
        case 27: // ESC
            glutLeaveMainLoop();
            break;
        default:
            break;
    }
    glutPostRedisplay();
}

void onSpecialKey(int key, int, int) {
    switch (key) {
        case GLUT_KEY_UP:
            queueDirection(0, -1);
            break;
        case GLUT_KEY_DOWN:
            queueDirection(0, 1);
            break;
        case GLUT_KEY_LEFT:
            queueDirection(-1, 0);
            break;
        case GLUT_KEY_RIGHT:
            queueDirection(1, 0);
            break;
        default:
            break;
    }
}

void onMouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        gGame.isDragging = (state == GLUT_DOWN);
        gGame.lastMouseX = x;
        gGame.lastMouseY = y;
    }
}

void onMotion(int x, int y) {
    if (!gGame.isDragging) return;
    int dx = x - gGame.lastMouseX;
    int dy = y - gGame.lastMouseY;

    gGame.camYaw += dx * 0.35f;
    gGame.camPitch += dy * 0.35f;

    if (gGame.camPitch > 82.0f) gGame.camPitch = 82.0f;
    if (gGame.camPitch < 15.0f) gGame.camPitch = 15.0f;

    gGame.lastMouseX = x;
    gGame.lastMouseY = y;
    glutPostRedisplay();
}

void onTimer(int) {
    int now = glutGet(GLUT_ELAPSED_TIME);
    float dt = (gPrevTimeMs == 0) ? 0.016f : (now - gPrevTimeMs) / 1000.0f;
    gPrevTimeMs = now;
    if (dt > 0.1f) dt = 0.1f;

    int prevScore = gGame.score;
    bool wasOver = gGame.gameOver;

    updateSnakeGame(gGame, dt);

    if (gGame.score != prevScore) {
        std::printf("Skor: %d | Panjang: %zu\n", gGame.score, gGame.snake.size());
    }
    if (!wasOver && gGame.gameOver) {
        std::printf("Game Over! Skor akhir: %d — Tekan R untuk main lagi.\n", gGame.score);
    }

    glutPostRedisplay();
    glutTimerFunc(16, onTimer, 0);
}

int main(int argc, char** argv) {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(860, 640);
    glutCreateWindow("Snake 3D - OpenGL & FreeGLUT");

    initSceneLighting();
    resetGame(gGame);

    glutDisplayFunc(onDisplay);
    glutReshapeFunc(onReshape);
    glutKeyboardFunc(onKeyboard);
    glutSpecialFunc(onSpecialKey);
    glutMouseFunc(onMouse);
    glutMotionFunc(onMotion);
    glutTimerFunc(16, onTimer, 0);

    std::printf("Kontrol: Panah / WASD (gerak), R (restart), P/Spasi (pause), Drag Mouse (sudut kamera), +/- (zoom), X (sumbu)\n");
    glutMainLoop();
    return 0;
}