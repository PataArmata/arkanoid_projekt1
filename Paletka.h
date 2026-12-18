#pragma once
#include <SFML/Graphics.hpp>

class Paletka {
private:
    float x;
    float y;
    float szerokosc;
    float wysokosc;
    float predkosc;
    sf::RectangleShape shape;

public:
    Paletka(float sx, float sy, float sszerokosc, float swysokosc, float spredkosc);

    void moveLeft();
    void moveRight();
    void clampToBounds(float width);
    void update(float windowWidth);
    void draw(sf::RenderTarget& target) const;
    void setPosition(sf::Vector2f pos);

    // Gettery
    float getX() const;
    float getY() const;
    float getSzerokosc() const;
    float getWysokosc() const;
};