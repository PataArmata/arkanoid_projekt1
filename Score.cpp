#include "Score.h"

void Score::registerHit() {
    points += 10;
}

void Score::reset() {
    points = 0;
}

int Score::getPoints() const {
    return points;
}