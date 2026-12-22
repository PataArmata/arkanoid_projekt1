#pragma once

class Score {
private:
    int points = 0;

public:
    void registerHit();
    void reset();
    int getPoints() const;
};