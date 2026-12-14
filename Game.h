#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

class Game {
private:
    float WIDTH = 800.f;
    float HEIGHT = 600.f;

    Paletka paletka;
    Pilka pilka;
    std::vector<Stone> bloki;
    bool gameOver = false;
    bool wygrana = false;
    int punkty = 0;
    int frameCounter = 0;
    float czasGry = 0.f;

    sf::Font font;
    sf::Text tekstPunkty;
    sf::Text tekstCzas;

public:
    Game();
    void reset();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);

    bool isGameOver() const { return gameOver; }
    bool czyWygrana() const { return wygrana; }
    int getPunkty() const { return punkty; }
    int getCzasSekundy() const { return static_cast<int>(czasGry); }

    Paletka& getPaletka() { return paletka; }
    Pilka& getPilka() { return pilka; }
    std::vector<Stone>& getBloki() { return bloki; }
};
