#include "Game.h"
#include <iostream>
#include <algorithm>

Game::Game()
    : window(sf::VideoMode({800, 600}), "Projekt 1. - Arkanoid"),
      menu(800.f, 600.f),
      currentState(ScreenState::Menu),
      paletka(400.f, 550.f, 100.f, 20.f, 8.f),
      pilka(400.f, 350.f, 4.f, -4.f, 8.f),
      tekstPunkty(font, "Punkty: 0", 20),
      tekstCzas(font, "Czas: 0 s", 20)
{
    window.setFramerateLimit(60);

    if (font.openFromFile("arial.ttf")) {
        tekstPunkty.setFillColor(sf::Color::White);
        tekstPunkty.setPosition({15.f, 10.f});

        tekstCzas.setFillColor(sf::Color::Yellow);
        tekstCzas.setPosition({670.f, 10.f});
    } else {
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

    tekstPunkty.setString("Punkty: 0");
    tekstCzas.setString("Czas: 0 s");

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
                        ostatnieWyniki = GameState::loadScores("wyniki.txt");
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

    if (bloki.empty()) {
        std::cout << "WYGRANA! KONIEC GRY\n";
        wygrana = true;
        gameOver = true;
        GameState::saveScore(punkty, "wyniki.txt");
        currentState = ScreenState::Summary;
    }

    if (pilka.getY() - pilka.getRadius() > HEIGHT) {
        std::cout << "MISS! KONIEC GRY\n";
        wygrana = false;
        gameOver = true;
        GameState::saveScore(punkty, "wyniki.txt");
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

        window.draw(tekstPunkty);
        window.draw(tekstCzas);
    }
    else if (currentState == ScreenState::Scores) {
        sf::Text title(font, "OSTATNIE 5 WYNIKOW:", 32);
        title.setFillColor(sf::Color::Cyan);
        title.setPosition({220.f, 80.f});
        window.draw(title);

        if (ostatnieWyniki.empty()) {
            sf::Text brak(font, "Brak zapisanych wynikow.", 24);
            brak.setFillColor(sf::Color::White);
            brak.setPosition({250.f, 200.f});
            window.draw(brak);
        } else {
            for (size_t i = 0; i < ostatnieWyniki.size(); ++i) {
                std::string linia = std::to_string(i + 1) + ". " + std::to_string(ostatnieWyniki[i]) + " pkt";
                sf::Text wynikText(font, linia, 26);
                wynikText.setFillColor(sf::Color::White);
                wynikText.setPosition({310.f, 160.f + i * 50.f});
                window.draw(wynikText);
            }
        }

        sf::Text powrot(font, "Nacisnij ESC, aby wrocic do menu", 20);
        powrot.setFillColor(sf::Color(180, 180, 180));
        powrot.setPosition({240.f, 480.f});
        window.draw(powrot);
    }
    else if (currentState == ScreenState::Summary) {
        std::string naglowekStr = wygrana ? "WYGRANA! GRATULACJE!" : "KONIEC GRY";
        sf::Color naglowekKolor = wygrana ? sf::Color::Green : sf::Color::Red;

        sf::Text naglowek(font, naglowekStr, 40);
        naglowek.setFillColor(naglowekKolor);
        naglowek.setPosition({220.f, 120.f});
        window.draw(naglowek);

        sf::Text wynikText(font, "Zdobyte punkty: " + std::to_string(punkty), 28);
        wynikText.setFillColor(sf::Color::White);
        wynikText.setPosition({260.f, 230.f});
        window.draw(wynikText);

        sf::Text czasText(font, "Czas gry: " + std::to_string(getCzasSekundy()) + " s", 28);
        czasText.setFillColor(sf::Color::Yellow);
        czasText.setPosition({260.f, 290.f});
        window.draw(czasText);

        sf::Text powrot(font, "Nacisnij ENTER lub ESC, aby wrocic do menu", 20);
        powrot.setFillColor(sf::Color(180, 180, 180));
        powrot.setPosition({195.f, 430.f});
        window.draw(powrot);
    }

    window.display();
}
