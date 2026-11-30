#include "game.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace {

const float STEP = 1.0f / 240.0f;  // шаг физики, чтобы мяч не "пролетал" сквозь кирпичи
const float PADDLE_SPEED = 15.0f;
const float MAX_BALL_SPEED = 17.0f;
const float MAX_BOUNCE_ANGLE = 60.0f * PI / 180.0f;
const int COLS = 10;

// Столкновение круга (мяч в плоскости XY) с прямоугольником.
// Если пересекаются - выталкиваем мяч наружу и возвращаем нормаль поверхности.
bool hitBox(vec3& p, float r, const vec3& center, const vec3& size, vec3& normal)
{
    float hx = size.x / 2, hy = size.y / 2;
    float cx = std::clamp(p.x, center.x - hx, center.x + hx);
    float cy = std::clamp(p.y, center.y - hy, center.y + hy);
    float dx = p.x - cx;
    float dy = p.y - cy;
    float d2 = dx * dx + dy * dy;

    if (d2 >= r * r)
        return false;

    if (d2 > 1e-8f) {
        float d = std::sqrt(d2);
        normal = vec3(dx / d, dy / d, 0);
        p.x = cx + normal.x * r;
        p.y = cy + normal.y * r;
    } else {
        // центр мяча уже внутри - выталкиваем через ближайшую сторону
        float ox = hx - std::fabs(p.x - center.x);
        float oy = hy - std::fabs(p.y - center.y);
        if (ox < oy) {
            normal = vec3(p.x < center.x ? -1.0f : 1.0f, 0, 0);
            p.x = center.x + normal.x * (hx + r);
        } else {
            normal = vec3(0, p.y < center.y ? -1.0f : 1.0f, 0);
            p.y = center.y + normal.y * (hy + r);
        }
    }
    return true;
}

// отражение скорости от поверхности с нормалью n: v' = v - 2(v,n)n
void reflect(vec3& v, const vec3& n)
{
    float vn = dot(v, n);
    if (vn < 0)
        v = v - n * (2 * vn);
}

}  // namespace

Game::Game()
{
    paddleSize = vec3(2.8f, 0.4f, 0.8f);
    ballRadius = 0.3f;
    newGame();
}

void Game::newGame()
{
    score = 0;
    lives = 3;
    level = 1;
    buildLevel();
}

void Game::buildLevel()
{
    bricks.clear();

    int rows = 5 + std::min(level - 1, 3);
    int strongRows = (level >= 3) ? 2 : 1;

    const vec3 size(1.4f, 0.55f, 0.8f);
    const float stepX = 1.5f, stepY = 0.75f;
    const float startX = -stepX * (COLS - 1) / 2;
    const float startY = 8.6f;

    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < COLS; col++) {
            // три вида раскладки, чередуются по уровням
            int pattern = (level - 1) % 3;
            if (pattern == 1 && (row + col) % 4 == 0)
                continue;
            if (pattern == 2 && std::fabs(col - 4.5f) > row + 0.6f)
                continue;

            Brick b;
            b.pos = vec3(startX + col * stepX, startY - row * stepY, 0);
            b.size = size;
            b.row = row;
            b.maxHp = (row < strongRows) ? 2 : 1;
            b.hp = b.maxHp;
            b.alive = true;
            bricks.push_back(b);
        }
    }

    paddlePos = vec3(0, -8.6f, 0);
    ballSpeed = std::min(9.0f + 0.7f * (level - 1), MAX_BALL_SPEED);
    state = State::Ready;
    putBallOnPaddle();
    hudDirty = true;
}

void Game::putBallOnPaddle()
{
    ballPos = paddlePos + vec3(0, paddleSize.y / 2 + ballRadius + 0.02f, 0);
    ballVel = vec3(0, 0, 0);
    accumulator = 0;
}

void Game::launch()
{
    if (state == State::GameOver) {
        newGame();
        return;
    }
    if (state != State::Ready)
        return;

    // небольшой случайный наклон, чтобы мяч не летал строго вертикально
    float a = ((std::rand() % 41) - 20) * PI / 180.0f;
    ballVel = vec3(std::sin(a), std::cos(a), 0) * ballSpeed;
    state = State::Playing;
    hudDirty = true;
}

void Game::togglePause()
{
    if (state == State::Playing)
        state = State::Paused;
    else if (state == State::Paused)
        state = State::Playing;
    hudDirty = true;
}

void Game::update(float dt, float paddleDir)
{
    if (state == State::Paused || state == State::GameOver)
        return;

    float limit = field::HALF_W - paddleSize.x / 2;
    paddlePos.x = std::clamp(paddlePos.x + paddleDir * PADDLE_SPEED * dt, -limit, limit);

    if (state == State::Ready) {
        putBallOnPaddle();
        return;
    }

    accumulator += dt;
    while (accumulator >= STEP && state == State::Playing) {
        physicsStep(STEP);
        accumulator -= STEP;
    }
}

void Game::physicsStep(float dt)
{
    ballPos += ballVel * dt;

    // платформа
    vec3 n;
    if (ballVel.y < 0 && hitBox(ballPos, ballRadius, paddlePos, paddleSize, n)) {
        if (n.y > 0.3f)
            bounceFromPaddle();
        else
            reflect(ballVel, n);  // попали в торец платформы
    }

    // кирпичи - за один шаг обрабатываем максимум одно столкновение
    for (Brick& b : bricks) {
        if (!b.alive || !hitBox(ballPos, ballRadius, b.pos, b.size, n))
            continue;

        reflect(ballVel, n);
        b.hp--;
        if (b.hp <= 0) {
            b.alive = false;
            score += 10 * b.maxHp + 5 * (8 - b.row);
        } else {
            score += 5;
        }
        ballSpeed = std::min(ballSpeed * 1.015f, MAX_BALL_SPEED);
        hudDirty = true;
        break;
    }

    // стенки проверяем последними, чтобы платформа не вытолкнула мяч за поле
    if (ballPos.x - ballRadius < -field::HALF_W) {
        ballPos.x = -field::HALF_W + ballRadius;
        ballVel.x = std::fabs(ballVel.x);
    }
    if (ballPos.x + ballRadius > field::HALF_W) {
        ballPos.x = field::HALF_W - ballRadius;
        ballVel.x = -std::fabs(ballVel.x);
    }
    if (ballPos.y + ballRadius > field::TOP) {
        ballPos.y = field::TOP - ballRadius;
        ballVel.y = -std::fabs(ballVel.y);
    }

    keepAngle();

    // мяч улетел вниз
    if (ballPos.y < field::BOTTOM) {
        lives--;
        hudDirty = true;
        if (lives <= 0) {
            state = State::GameOver;
        } else {
            state = State::Ready;
            putBallOnPaddle();
        }
        return;
    }

    bool anyLeft = std::any_of(bricks.begin(), bricks.end(),
                               [](const Brick& b) { return b.alive; });
    if (!anyLeft) {
        level++;
        buildLevel();
    }
}

void Game::bounceFromPaddle()
{
    // угол отскока зависит от того, в какую часть платформы попал мяч:
    // центр - вверх, края - под углом до 60 градусов
    float k = (ballPos.x - paddlePos.x) / (paddleSize.x / 2 + ballRadius);
    k = std::clamp(k, -1.0f, 1.0f);
    float angle = k * MAX_BOUNCE_ANGLE;

    ballVel = vec3(std::sin(angle), std::cos(angle), 0) * ballSpeed;
    ballPos.y = paddlePos.y + paddleSize.y / 2 + ballRadius;
}

// Не даем мячу лететь почти горизонтально (иначе он часами бьется между стенками)
// и держим модуль скорости равным ballSpeed.
void Game::keepAngle()
{
    float minVy = 0.3f * ballSpeed;
    if (std::fabs(ballVel.y) < minVy) {
        float sy = (ballVel.y < 0) ? -1.0f : 1.0f;
        float sx = (ballVel.x < 0) ? -1.0f : 1.0f;
        ballVel.y = sy * minVy;
        ballVel.x = sx * std::sqrt(ballSpeed * ballSpeed - minVy * minVy);
    }
    ballVel = normalize(ballVel) * ballSpeed;
}
