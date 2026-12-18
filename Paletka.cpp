#include "Paletka.h"

Paletka::Paletka(float sx, float sy, float sszerokosc, float swysokosc, float spredkosc)
    : x(sx), y(sy), szerokosc(sszerokosc), wysokosc(swysokosc), predkosc(spredkosc) {
    shape.setSize({szerokosc, wysokosc});
    shape.setOrigin({szerokosc / 2.f, wysokosc / 2.f});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color(104, 18, 224));
}

void Paletka::moveLeft() {
    x -= predkosc;
    shape.setPosition({x, y});
}

void Paletka::moveRight() {
    x += predkosc;
    shape.setPosition({x, y});
}

void Paletka::clampToBounds(float width) {
    if (x - szerokosc / 2.f < 0.f) {
        x = szerokosc / 2.f;
    }
    if (x + szerokosc / 2.f > width) {
        x = width - szerokosc / 2.f;
    }
    shape.setPosition({x, y});
}

void Paletka::update(float windowWidth) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        moveRight();
    }
    clampToBounds(windowWidth);
}

void Paletka::draw(sf::RenderTarget& target) const {
    target.draw(shape);
}

void Paletka::setPosition(sf::Vector2f pos) {
    x = pos.x;
    y = pos.y;
    shape.setPosition({x, y});
}

float Paletka::getX() const { return x; }
float Paletka::getY() const { return y; }
float Paletka::getSzerokosc() const { return szerokosc; }
float Paletka::getWysokosc() const { return wysokosc; }