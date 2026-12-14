#pragma once
#include <SFML/Graphics.hpp>
#include <cmath>
#include "Paletka.h"
#include "Stone.h"

class Pilka {
private:
    float x, y;
    float vx, vy;
    float radius;
    sf::CircleShape shape;

public:
    Pilka(float sx, float sy, float svx, float svy, float sradius)
        : x(sx), y(sy), vx(svx), vy(svy), radius(sradius)
    {
        shape.setRadius(radius);
        shape.setOrigin({radius, radius});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color(18, 224, 214));
    }

    void move() {
        x += vx;
        y += vy;
        shape.setPosition({x, y});
    }

    void bounceX() {
        vx = -vx;
    }

    void bounceY() {
        vy = -vy;
    }

    void collideWalls(float width, float height) {
        if (x - radius <= 0.f) {
            bounceX();
            x = radius;
        }
        else if (x + radius >= width) {
            bounceX();
            x = width - radius;
        }

        if (y - radius <= 0.f) {
            bounceY();
            y = radius;
        }
    }

    bool collidePaddle(const Paletka& p) {
        float palX = p.getX();
        float palY = p.getY();
        float palW = p.getSzerokosc();
        float palH = p.getWysokosc();

        bool horizontal = (x >= palX - palW / 2.f) && (x <= palX + palW / 2.f);
        bool vertical = ((y + radius) >= (palY - palH / 2.f)) && ((y - radius) < (palY - palH / 2.f));

        if (horizontal && vertical) {
            vy = -std::abs(vy);
            y = (palY - palH / 2.f) - radius;
            shape.setPosition({x, y});
            return true;
        }
        return false;
    }

    bool collideBlock(Stone& blok) {
        if (blok.isDestroyed()) {
            return false;
        }

        float bx = blok.getPosition().x;
        float by = blok.getPosition().y;
        float bw = blok.getSize().x;
        float bh = blok.getSize().y;

        bool wZakresieX = (x + radius >= bx) && (x - radius <= bx + bw);
        bool wZakresieY = (y + radius >= by) && (y - radius <= by + bh);

        if (wZakresieX && wZakresieY) {
            blok.trafienie();
            vy = -vy;
            return true;
        }
        return false;
    }

    void update(float windowWidth, float windowHeight) {
        move();
        collideWalls(windowWidth, windowHeight);
    }

    void draw(sf::RenderTarget& target) const {
        target.draw(shape);
    }

    void reset(sf::Vector2f pos, sf::Vector2f vel) {
    x = pos.x;
    y = pos.y;
    vx = vel.x;
    vy = vel.y;
    shape.setPosition({x, y});
}

    // Gettery debug
    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return radius; }
};