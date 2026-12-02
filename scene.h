#ifndef SCENE_H
#define SCENE_H

#include "state.h"

void initSceneLighting();
void setupSceneCamera(const GameState& state);
void updateSnakeGame(GameState& state, float dt);
void renderSnakeScene(const GameState& state);

#endif