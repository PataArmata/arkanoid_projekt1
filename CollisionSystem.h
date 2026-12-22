#pragma once
#include "Pilka.h"
#include "Paletka.h"
#include "Stone.h"

class CollisionSystem {
public:
    bool resolveBallPaddle(Pilka& ball, const Paletka& paddle);
    bool resolveBallBlock(Pilka& ball, Stone& block);
    void resolveBallWalls(Pilka& ball, float width, float height);
};