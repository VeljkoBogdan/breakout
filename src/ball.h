#pragma once

#include "raylib.h"

class Ball {
public:
    Ball();
    void update(float delta);
    void draw();
    Vector2 getCenter();
    float getRadius();
    void invertY();
    void invertX();
    void increaseSpeed();
    void reset();
private:
    Vector2 position;
    Vector2 direction;
    float speed;
    float radius;
};