#include "paddle.h"

Paddle::Paddle() {
    this->speed = 500.0f;
    this->position = Vector2{GetScreenWidth()/2.0f, GetScreenHeight() - 20.0f};
    this->bounds = Rectangle{position.x - 40.0f, position.y, 80.0f, 10.0f};
}

void Paddle::update(float delta) {
    if (IsKeyDown(KEY_A)) {
        position.x -= speed * delta;
    }
    if (IsKeyDown(KEY_D)) {
        position.x += speed * delta;
    }

    this->bounds.x = position.x;
    this->bounds.y = position.y;
}

void Paddle::draw() {
    DrawRectangle(bounds.x, bounds.y, bounds.width, bounds.height, RAYWHITE);
}

Rectangle Paddle::getBounds() {
    return bounds;
}

void Paddle::reset() {
    this->speed = 500.0f;
    this->position = Vector2{GetScreenWidth()/2.0f, GetScreenHeight() - 20.0f};
    this->bounds = Rectangle{position.x - 40.0f, position.y, 80.0f, 10.0f};
}
