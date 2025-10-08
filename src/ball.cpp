#include "ball.h"

Ball::Ball() {
    this->direction = Vector2{1, 1};
    this->position = Vector2{GetScreenWidth() / 2.0f, GetScreenHeight() - 50.0f};
    this->radius = 8.0f;
    this->speed = 250.0f;
}

void Ball::update(float delta) {
    position.x += direction.x * speed * delta;
    position.y += direction.y * speed * delta;
}

void Ball::draw() {
    DrawCircle(position.x, position.y, radius, RAYWHITE);
}

Vector2 Ball::getCenter() {
    return position;
}

float Ball::getRadius() {
    return radius;
}

void Ball::invertY() {
    direction.y *= -1;
}

void Ball::invertX() {
    direction.x *= -1;
}

void Ball::increaseSpeed() {
    if (speed <= 300.0f) speed += 2;
}

void Ball::reset() {
    this->direction = Vector2{1, 1};
    this->position = Vector2{GetScreenWidth() / 2.0f, GetScreenHeight() - 50.0f};
    this->radius = 8.0f;
    this->speed = 250.0f;
}
