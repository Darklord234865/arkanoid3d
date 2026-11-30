#include "game.h"

#include <algorithm>
#include <cmath>

namespace {
const float PADDLE_SPEED = 15.0f;
const int COLS = 10;
const int ROWS = 5;
}

Game::Game()
{
    paddleSize = vec3(2.8f, 0.4f, 0.8f);
    ballRadius = 0.3f;
    reset();
}

void Game::reset()
{
    buildLevel();
}

void Game::buildLevel()
{
    bricks.clear();

    const vec3 size(1.4f, 0.55f, 0.8f);
    const float stepX = 1.5f, stepY = 0.75f;
    const float startX = -stepX * (COLS - 1) / 2;
    const float startY = 8.6f;

    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            Brick b;
            b.pos = vec3(startX + col * stepX, startY - row * stepY, 0);
            b.size = size;
            b.row = row;
            b.alive = true;
            bricks.push_back(b);
        }
    }

    paddlePos = vec3(0, -8.6f, 0);
    putBallOnPaddle();
}

void Game::putBallOnPaddle()
{
    ballPos = paddlePos + vec3(0, paddleSize.y / 2 + ballRadius + 0.02f, 0);
}

void Game::update(float dt, float paddleDir)
{
    float limit = field::HALF_W - paddleSize.x / 2;
    paddlePos.x = std::clamp(paddlePos.x + paddleDir * PADDLE_SPEED * dt, -limit, limit);

    // мяч пока просто едет вместе с платформой
    putBallOnPaddle();
}
