#include "Game.h"
#include <iostream>
#include <algorithm>

Game::Game()
    : window(sf::VideoMode({800, 600}), "Projekt 1. - Arkanoid"),
      menu(800.f, 600.f),
      currentState(ScreenState::Menu),
      paletka(400.f, 550.f, 100.f, 20.f, 8.f),
      pilka(400.f, 350.f, 4.f, -4.f, 8.f),
      ekrany(font)
{
    window.setFramerateLimit(60);

    if (!font.openFromFile("arial.ttf")) {
        std::cerr << "BLAD: Nie udalo sie zaladowac arial.ttf!\n";
    }

    reset();
}

void Game::run() {
    while (window.isOpen()) {
        sf::Time dt = clock.restart();
        processEvents();
        update(dt);
        render();
    }
}

void Game::reset() {
    gameOver = false;
    wygrana = false;
    punkty = 0;
    czasGry = 0.f;
    frameCounter = 0;

    ekrany.aktualizujHUD(0, 0);

    paletka.setPosition({400.f, 550.f});
    pilka.reset({400.f, 350.f}, {4.f, -4.f});

    bloki.clear();

    const int ILOSC_KOLUMN = 8;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    bloki.reserve(ILOSC_KOLUMN * ILOSC_WIERSZY);

    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;

            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            bloki.emplace_back(
                sf::Vector2f(posX, posY),
                sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y),
                L
            );
        }
    }
}

void Game::processEvents() {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }

        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            if (currentState == ScreenState::Menu) {
                if (keyPressed->scancode == sf::Keyboard::Scancode::Up) {
                    menu.przesunG();
                }
                else if (keyPressed->scancode == sf::Keyboard::Scancode::Down) {
                    menu.przesunD();
                }
                else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                    int wybrane = menu.getSelectedItem();

                    if (wybrane == 0) {
                        reset();
                        currentState = ScreenState::Playing;
                    }
                    else if (wybrane == 1) {
                        GameState gs;
                        if (gs.loadFromFile("zapis.txt")) {
                            reset();
                            gs.apply(paletka, pilka, bloki);
                            currentState = ScreenState::Playing;
                        }
                    }
                    else if (wybrane == 2) {
                        ostatnieWyniki = ScoreManager::loadScores("wyniki.txt");
                        currentState = ScreenState::Scores;
                    }
                    else if (wybrane == 3) {
                        window.close();
                    }
                }
            }
            else if (currentState == ScreenState::Playing) {
                if (keyPressed->scancode == sf::Keyboard::Scancode::S) {
                    GameState gs;
                    gs.capture(paletka, pilka, bloki);
                    if (gs.saveToFile("zapis.txt")) {
                        std::cout << "Gra zapisana!\n";
                    } else {
                        std::cout << "Blad zapisu gry!\n";
                    }
                }
                else if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                    currentState = ScreenState::Menu;
                }
            }
            else if (currentState == ScreenState::Scores) {
                if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                    currentState = ScreenState::Menu;
                }
            }
            else if (currentState == ScreenState::Summary) {
                if (keyPressed->scancode == sf::Keyboard::Scancode::Escape ||
                    keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                    currentState = ScreenState::Menu;
                }
            }
        }
    }
}

void Game::update(sf::Time dt) {
    if (currentState != ScreenState::Playing) return;
    if (gameOver) return;

    czasGry += dt.asSeconds();
    int sekundy = static_cast<int>(czasGry);

    paletka.update(WIDTH);
    pilka.update(WIDTH, HEIGHT);

    if (pilka.collidePaddle(paletka)) {
        std::cout << "HIT PADDLE\n";
    }

    for (auto& blok : bloki) {
        if (pilka.collideBlock(blok)) {
            punkty += 10;
            break;
        }
    }

    ekrany.aktualizujHUD(punkty, sekundy);

    bloki.erase(
        std::remove_if(bloki.begin(), bloki.end(),
                       [](const Stone& blok) { return blok.isDestroyed(); }),
        bloki.end()
    );

    if (bloki.empty()) {
        std::cout << "WYGRANA! KONIEC GRY\n";
        wygrana = true;
        gameOver = true;
        ScoreManager::saveScore(punkty, "wyniki.txt");
        currentState = ScreenState::Summary;
    }

    if (pilka.getY() - pilka.getRadius() > HEIGHT) {
        std::cout << "MISS! KONIEC GRY\n";
        wygrana = false;
        gameOver = true;
        ScoreManager::saveScore(punkty, "wyniki.txt");
        currentState = ScreenState::Summary;
    }

    frameCounter++;
    if (frameCounter % 30 == 0) {
        std::cout << "x=" << pilka.getX() << " y=" << pilka.getY()
                  << " vx=" << pilka.getVx() << " vy=" << pilka.getVy() << std::endl;
    }
}

void Game::render() {
    window.clear(sf::Color(20, 20, 30));

    if (currentState == ScreenState::Menu) {
        menu.draw(window);
    }
    else if (currentState == ScreenState::Playing) {
        paletka.draw(window);
        pilka.draw(window);

        for (const auto& blok : bloki) {
            blok.draw(window);
        }

        ekrany.rysujHUD(window);
    }
    else if (currentState == ScreenState::Scores) {
        ekrany.rysujWyniki(window, ostatnieWyniki);
    }
    else if (currentState == ScreenState::Summary) {
        ekrany.rysujPodsumowanie(window, wygrana, punkty, getCzasSekundy());
    }

    window.display();
}
