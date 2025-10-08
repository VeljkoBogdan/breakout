#pragma once

#include "raylib.h"

class Block {
public:
    Block(Vector2 position, float width, float height);
    void draw();

    Rectangle bounds;
    bool exists;
};