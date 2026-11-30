#pragma once
#include <vector>

#include "mathlib.h"

// Размеры поля. Игра идет в плоскости XY (z = 0), ось Z смотрит "вверх" к камере.
namespace field {
const float HALF_W = 8.0f;   // поле по X: [-8; 8]
const float TOP = 10.0f;     // верхняя стенка
const float BOTTOM = -10.0f; // ниже этой линии мяч потерян
const float WALL = 0.5f;     // толщина стенок
}

struct Brick {
    vec3 pos;   // центр
    vec3 size;
    int row;
    bool alive;
};

class Game {
public:
    Game();

    void reset();
    void update(float dt, float paddleDir);  // paddleDir: -1 влево, 1 вправо, 0 стоим
    void launch();

    // все, что нужно для отрисовки
    std::vector<Brick> bricks;
    vec3 paddlePos;
    vec3 paddleSize;
    vec3 ballPos;
    float ballRadius;

private:
    void buildLevel();
    void putBallOnPaddle();
    void physicsStep(float dt);
    void bounceFromPaddle();
    void keepAngle();

    bool playing = false;
    vec3 ballVel;
    float ballSpeed = 0;
    float accumulator = 0;
};
