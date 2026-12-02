#include "primitives.h"
#include <GL/freeglut.h>

void drawAxes(float length) {
    glDisable(GL_LIGHTING);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        // X (Merah)
        glColor3f(1.0f, 0.25f, 0.25f);
        glVertex3f(0.0f, 0.02f, 0.0f);
        glVertex3f(length, 0.02f, 0.0f);

        // Y (Hijau)
        glColor3f(0.25f, 1.0f, 0.25f);
        glVertex3f(0.0f, 0.02f, 0.0f);
        glVertex3f(0.0f, length, 0.0f);

        // Z (Biru)
        glColor3f(0.35f, 0.6f, 1.0f);
        glVertex3f(0.0f, 0.02f, 0.0f);
        glVertex3f(0.0f, 0.02f, length);
    glEnd();
    glLineWidth(1.0f);
    glEnable(GL_LIGHTING);
}

void drawCheckerBoard(int halfSize, float tileSize) {
    // Menggambar petak papan menggunakan primitive GL_QUADS
    glBegin(GL_QUADS);
        glNormal3f(0.0f, 1.0f, 0.0f);
        for (int gx = -halfSize; gx <= halfSize; ++gx) {
            for (int gz = -halfSize; gz <= halfSize; ++gz) {
                bool even = ((gx + gz) & 1) == 0;
                if (even) {
                    glColor3f(0.15f, 0.20f, 0.27f);
                } else {
                    glColor3f(0.11f, 0.15f, 0.21f);
                }

                float x0 = (gx - 0.5f) * tileSize;
                float x1 = (gx + 0.5f) * tileSize;
                float z0 = (gz - 0.5f) * tileSize;
                float z1 = (gz + 0.5f) * tileSize;

                glVertex3f(x0, 0.0f, z0);
                glVertex3f(x0, 0.0f, z1);
                glVertex3f(x1, 0.0f, z1);
                glVertex3f(x1, 0.0f, z0);
            }
        }
    glEnd();
}

void drawArenaWalls(int halfSize, float tileSize) {
    float span = (halfSize * 2 + 1) * tileSize;
    float edge = (halfSize + 0.5f) * tileSize;
    float wallH = 0.65f;
    float wallT = 0.35f;

    // Dinding pembatas 4 sisi memakai primitive kubus & transformasi
    // Utara (-Z)
    glPushMatrix();
        glTranslatef(0.0f, wallH * 0.5f, -edge - wallT * 0.5f);
        glScalef(span + wallT * 2.0f, wallH, wallT);
        glColor3f(0.28f, 0.36f, 0.48f);
        glutSolidCube(1.0);
    glPopMatrix();

    // Selatan (+Z)
    glPushMatrix();
        glTranslatef(0.0f, wallH * 0.5f, edge + wallT * 0.5f);
        glScalef(span + wallT * 2.0f, wallH, wallT);
        glColor3f(0.28f, 0.36f, 0.48f);
        glutSolidCube(1.0);
    glPopMatrix();

    // Barat (-X)
    glPushMatrix();
        glTranslatef(-edge - wallT * 0.5f, wallH * 0.5f, 0.0f);
        glScalef(wallT, wallH, span);
        glColor3f(0.24f, 0.32f, 0.43f);
        glutSolidCube(1.0);
    glPopMatrix();

    // Timur (+X)
    glPushMatrix();
        glTranslatef(edge + wallT * 0.5f, wallH * 0.5f, 0.0f);
        glScalef(wallT, wallH, span);
        glColor3f(0.24f, 0.32f, 0.43f);
        glutSolidCube(1.0);
    glPopMatrix();
}

void drawSnakeSegment(float x, float y, float z, float size, bool isHead, int dirX, int dirZ, float t) {
    glPushMatrix();
        glTranslatef(x, y, z);

        // Orientasi hadap kepala ular sesuai arah gerak
        float yawDeg = 0.0f;
        if (dirX == 1)       yawDeg = 90.0f;
        else if (dirX == -1) yawDeg = -90.0f;
        else if (dirZ == 1)  yawDeg = 0.0f;
        else if (dirZ == -1) yawDeg = 180.0f;
        glRotatef(yawDeg, 0.0f, 1.0f, 0.0f);

        // Badan utama (kubus dengan skala halus)
        glPushMatrix();
            glScalef(size, size * 0.88f, size);
            if (isHead) {
                glColor3f(0.22f, 0.90f, 0.45f);
            } else {
                glColor3f(0.11f, 0.68f, 0.34f);
            }
            glutSolidCube(1.0);
        glPopMatrix();

        // Detail mata pada kepala ular memakai primitive bola kecil
        if (isHead) {
            glPushMatrix();
                glTranslatef(size * 0.26f, size * 0.16f, size * 0.36f);
                glColor3f(0.95f, 0.98f, 0.95f);
                glutSolidSphere(size * 0.14f, 12, 12);
                glTranslatef(0.0f, 0.0f, size * 0.08f);
                glColor3f(0.08f, 0.10f, 0.12f);
                glutSolidSphere(size * 0.08f, 10, 10);
            glPopMatrix();

            glPushMatrix();
                glTranslatef(-size * 0.26f, size * 0.16f, size * 0.36f);
                glColor3f(0.95f, 0.98f, 0.95f);
                glutSolidSphere(size * 0.14f, 12, 12);
                glTranslatef(0.0f, 0.0f, size * 0.08f);
                glColor3f(0.08f, 0.10f, 0.12f);
                glutSolidSphere(size * 0.08f, 10, 10);
            glPopMatrix();

            // Lidah kecil bergerak halus memakai GL_TRIANGLES
            float tongueOut = (t > 0.5f) ? 0.14f : 0.08f;
            glDisable(GL_LIGHTING);
            glBegin(GL_TRIANGLES);
                glColor3f(0.95f, 0.22f, 0.32f);
                glVertex3f(0.0f, -0.05f, size * 0.5f + tongueOut);
                glVertex3f(-0.06f, -0.05f, size * 0.5f);
                glVertex3f( 0.06f, -0.05f, size * 0.5f);
            glEnd();
            glEnable(GL_LIGHTING);
        }
    glPopMatrix();
}

void drawFoodItem(float x, float y, float z, float spinAngle, float bobOffset) {
    glPushMatrix();
        glTranslatef(x, y + bobOffset, z);
        glRotatef(spinAngle, 0.0f, 1.0f, 0.0f);

        // Badan buah/target memakai primitive bola
        glColor3f(0.96f, 0.28f, 0.24f);
        glutSolidSphere(0.34f, 20, 20);

        // Tangkai kecil memakai primitive segitiga/piramida
        glPushMatrix();
            glTranslatef(0.0f, 0.32f, 0.0f);
            glColor3f(0.25f, 0.78f, 0.32f);
            glBegin(GL_TRIANGLES);
                glVertex3f(0.0f, 0.22f, 0.0f);
                glVertex3f(-0.14f, 0.0f, 0.10f);
                glVertex3f( 0.14f, 0.0f, 0.10f);
            glEnd();
        glPopMatrix();
    glPopMatrix();
}   