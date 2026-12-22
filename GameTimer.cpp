#include "GameTimer.h"

void GameTimer::update(float dt) {
    elapsedTime += dt;
}

void GameTimer::reset() {
    elapsedTime = 0.f;
}

int GameTimer::getSeconds() const {
    return static_cast<int>(elapsedTime);
}