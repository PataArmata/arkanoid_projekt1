#pragma once
#include <SFML/Graphics.hpp>

class Pilka {
private:
    float x, y;
    float vx, vy;
    float radius;
    sf::CircleShape shape;

public:
    Pilka(float sx, float sy, float svx, float svy, float sradius);

    void move();
    void bounceX();
    void bounceY();
    void draw(sf::RenderTarget& target) const;
    void reset(sf::Vector2f pos, sf::Vector2f vel);

    //Gettery debug
    float getX() const;
    float getY() const;
    float getVx() const;
    float getVy() const;
    float getRadius() const;
};
