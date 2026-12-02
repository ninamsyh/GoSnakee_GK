#ifndef PRIMITIVES_H
#define PRIMITIVES_H

void drawAxes(float length = 4.0f);
void drawCheckerBoard(int halfSize, float tileSize = 1.0f);
void drawArenaWalls(int halfSize, float tileSize = 1.0f);
void drawSnakeSegment(float x, float y, float z, float size, bool isHead, int dirX, int dirZ, float t);
void drawFoodItem(float x, float y, float z, float spinAngle, float bobOffset);

#endif