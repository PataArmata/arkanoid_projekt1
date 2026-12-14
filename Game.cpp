#include "Game.h"
#include <iostream>
#include <algorithm>

Game::Game()
    : paletka(400.f, 550.f, 100.f, 20.f, 8.f),
      pilka(400.f, 350.f, 4.f, -4.f, 8.f),
      tekstPunkty(font, "Punkty: 0", 20),
      tekstCzas(font, "Czas: 0 s", 20)
{
    if (font.openFromFile("arial.ttf")) {
        tekstPunkty.setFillColor(sf::Color::White);
        tekstPunkty.setPosition({15.f, 10.f});

        tekstCzas.setFillColor(sf::Color::Yellow);
        tekstCzas.setPosition({670.f, 10.f}); }
        reset();
    }

    void Game::reset() {
    gameOver = false;
    wygrana = false;
    punkty = 0;
    czasGry = 0.f;
    frameCounter = 0;

    tekstPunkty.setString("Punkty: 0");
    tekstCzas.setString("Czas: 0 s");

    paletka.setPosition({400.f, 550.f});
    pilka.reset({400.f, 350.f}, {4.f, -4.f});

    bloki.clear();

    const int ILOSC_KOLUMN = 8;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;

            int L;
            if (y < 1) {    
            L = 3;       
            }
            else if (y < 3) {    
                L = 2;   
            }
            else { 
                L = 1;
            }

            bloki.emplace_back(
                sf::Vector2f(posX, posY),
                sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y),
                L
            );
        }
    }
}

void Game::update(sf::Time dt) {
    if (gameOver) return;

    czasGry += dt.asSeconds();
    int sekundy = static_cast<int>(czasGry);
    tekstCzas.setString("Czas: " + std::to_string(sekundy) + " s");

    paletka.update(WIDTH);
    pilka.update(WIDTH, HEIGHT);

    if (pilka.collidePaddle(paletka)) {
        std::cout << "HIT PADDLE\n";
    }

    for (auto& blok : bloki) {
        if (pilka.collideBlock(blok)) {
            punkty += 10;
            tekstPunkty.setString("Punkty: " + std::to_string(punkty));
            break;
        }
    }

    bloki.erase(
        std::remove_if(bloki.begin(), bloki.end(),
                       [](const Stone& blok) { return blok.isDestroyed(); }),
        bloki.end()
    );

    if (pilka.getY() - pilka.getRadius() > HEIGHT) {
    std::cout << "MISS! KONIEC GRY\n";
    gameOver = true;
}

    frameCounter++;
    if (frameCounter % 30 == 0) {
        std::cout << "x=" << pilka.getX() << " y=" << pilka.getY()
                  << " vx=" << pilka.getVx() << " vy=" << pilka.getVy() << std::endl;
    }
}

void Game::render(sf::RenderTarget& target) {
    paletka.draw(target);
    pilka.draw(target);

    for (const auto& blok : bloki) {
        blok.draw(target);
    }
    target.draw(tekstPunkty);
target.draw(tekstCzas);
}