#include "raylib.h"
#include "resource_dir.h"
#include "paddle.h"
#include "ball.h"
#include "block.h"
#include <vector>

std::vector<Block> blocks;

void resetGame(int* score, int* lives) {
    for (auto& block : blocks) block.exists = true;
    *score = 0;
    *lives = 3;
}

void initBlocks(int xAmount, int yAmount) {
    blocks.clear();

    float totalWidth = GetScreenWidth();
    float totalHeight = GetScreenHeight() / 4.0f;
    float blockWidth = totalWidth / xAmount;
    float blockHeight = totalHeight / yAmount;

    for (int x = 0; x < xAmount; x++) {
        for(int y = 0; y < yAmount; y++) {
            blocks.push_back(Block(Vector2{(float)(x * blockWidth), (float)(y * blockHeight)}, blockWidth, blockHeight));
        }
    }
}

void checkBallCollisions(Ball* ball, Paddle* paddle, int* score, int* lives) {
        if (CheckCollisionCircleRec(ball->getCenter(), ball->getRadius(), paddle->getBounds())) ball->invertY(); // collision with paddle

        if (ball->getCenter().x < 0 || ball->getCenter().x > GetScreenWidth()) ball->invertX(); // col with walls
        if (ball->getCenter().y < 0) ball->invertY(); // col with ceiling
        if (ball->getCenter().y > GetScreenHeight()) {
            ball->invertY();
            (*lives)--;
            if ((*lives) <= 0) {
                resetGame(score, lives);
                ball->reset();
                paddle->reset();
            }
        }

        // col with bricks
        for (auto& block : blocks) {
            if (block.exists && CheckCollisionCircleRec(ball->getCenter(), ball->getRadius(), block.bounds)) {
                block.exists = false;
                ball->invertY();
                ball->increaseSpeed();
                (*score)++;
                break;
            }
        }
}

int main ()
{
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
	InitWindow(1280, 800, "Breakout");
	SearchAndSetResourceDir("resources");

    Paddle paddle = Paddle();
    Ball ball = Ball();
    int score = 0;
    int lives = 3;
    initBlocks(20, 8);
	
	while (!WindowShouldClose())
	{
        float delta = GetFrameTime();

        ball.update(delta);
        paddle.update(delta);

        const char* scoreText = TextFormat("Score: %d", score);
        const char* livesText = TextFormat("Lives: %d", lives);

        checkBallCollisions(&ball, &paddle, &score, &lives);

		BeginDrawing();
		ClearBackground(BLACK);
		
        for (auto& block : blocks) block.draw();
        paddle.draw();
        ball.draw();

        DrawText(scoreText, 10, 10, 24, RED);
        DrawText(livesText, 10, 30, 24, GREEN);

		EndDrawing();
	}

	CloseWindow();
	return 0;
}
