#pragma once

class GameTimer {
private:
    float elapsedTime = 0.f;

public:
    void update(float dt);
    void reset();
    int getSeconds() const;
};