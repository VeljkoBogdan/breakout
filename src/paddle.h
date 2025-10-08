#pragma once

#include "raylib.h"

class Paddle {
public:
    Paddle();
    void update(float delta);
    void draw();
    Rectangle getBounds();
    void reset();
private:
    Vector2 position;
    Rectangle bounds;
    float speed;
};