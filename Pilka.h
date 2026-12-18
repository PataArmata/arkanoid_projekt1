#pragma once
#include <SFML/Graphics.hpp>
#include "Paletka.h"
#include "Stone.h"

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
    void collideWalls(float width, float height);
    bool collidePaddle(const Paletka& p);
    bool collideBlock(Stone& blok);
    void update(float windowWidth, float windowHeight);
    void draw(sf::RenderTarget& target) const;
    void reset(sf::Vector2f pos, sf::Vector2f vel);

    // Gettery debug
    float getX() const;
    float getY() const;
    float getVx() const;
    float getVy() const;
    float getRadius() const;
};