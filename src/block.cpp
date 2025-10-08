#include "block.h"

Block::Block(Vector2 position, float width, float height) {
    this->bounds = Rectangle{position.x, position.y, width, height};
    this->exists = true;
}

void Block::draw() {
    if (exists) DrawRectangleRec(bounds, RAYWHITE);
}
