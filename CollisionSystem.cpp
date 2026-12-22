#include "CollisionSystem.h"
#include <cmath>

bool CollisionSystem::resolveBallPaddle(Pilka& ball, const Paletka& paddle) {
    float x = ball.getX();
    float y = ball.getY();
    float radius = ball.getRadius();

    float palX = paddle.getX();
    float palY = paddle.getY();
    float palW = paddle.getSzerokosc();
    float palH = paddle.getWysokosc();

    bool horizontal = (x >= palX - palW / 2.f) && (x <= palX + palW / 2.f);
    bool vertical = ((y + radius) >= (palY - palH / 2.f)) && ((y - radius) < (palY - palH / 2.f));

    if (horizontal && vertical) {
        ball.reset({x, (palY - palH / 2.f) - radius}, {ball.getVx(), -std::abs(ball.getVy())});
        return true;
    }
    return false;
}

bool CollisionSystem::resolveBallBlock(Pilka& ball, Stone& block) {
    if (block.isDestroyed()) {
        return false;
    }

    float x = ball.getX();
    float y = ball.getY();
    float radius = ball.getRadius();

    float bx = block.getPosition().x;
    float by = block.getPosition().y;
    float bw = block.getSize().x;
    float bh = block.getSize().y;

    bool wZakresieX = (x + radius >= bx) && (x - radius <= bx + bw);
    bool wZakresieY = (y + radius >= by) && (y - radius <= by + bh);

    if (wZakresieX && wZakresieY) {
        block.trafienie();
        ball.bounceY();
        return true;
    }
    return false;
}

void CollisionSystem::resolveBallWalls(Pilka& ball, float width, float height) {
    float x = ball.getX();
    float y = ball.getY();
    float radius = ball.getRadius();

    if (x - radius <= 0.f) {
        ball.reset({radius, y}, {-ball.getVx(), ball.getVy()});
    }
    else if (x + radius >= width) {
        ball.reset({width - radius, y}, {-ball.getVx(), ball.getVy()});
    }

    if (y - radius <= 0.f) {
        ball.reset({ball.getX(), radius}, {ball.getVx(), -ball.getVy()});
    }
}