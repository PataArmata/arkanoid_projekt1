#include "App.h"
#include <iostream>
#include <string>

App::App()
    : window(sf::VideoMode({800, 600}), "Projekt 1. - Arkanoid"),
      menu(800.f, 600.f),
      currentState(ScreenState::Menu)
{
    window.setFramerateLimit(60);

    if (!font.openFromFile("arial.ttf")) {
        std::cerr << "BLAD: Nie udalo sie zaladowac arial.ttf!\n";
    }
}

void App::run() {
    while (window.isOpen()) {
        sf::Time dt = clock.restart();
        processEvents();
        update(dt);
        render();
    }
}

void App::processEvents() {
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
                        game.reset();
                        currentState = ScreenState::Playing;
                    }
                    else if (wybrane == 1) {
                        GameState gs;
                        if (gs.loadFromFile("zapis.txt")) {
                            game.reset();
                            gs.apply(game.getPaletka(), game.getPilka(), game.getBloki());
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
                    gs.capture(game.getPaletka(), game.getPilka(), game.getBloki());
                    if (gs.saveToFile("zapis.txt"))
                        {
                            std::cout << "Gra zapisana!\n";
                        }
                        else
                        {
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

void App::update(sf::Time dt) {
    if (currentState == ScreenState::Playing) {
        game.update(dt);
        if (game.isGameOver()) {
            GameState::saveScore(game.getPunkty(), "wyniki.txt");
            currentState = ScreenState::Summary;
        }
    }
}

void App::render() {
    window.clear(sf::Color(20, 20, 30));

    if (currentState == ScreenState::Menu) {
        menu.draw(window);
    }
    else if (currentState == ScreenState::Playing) {
        game.render(window);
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
        std::string naglowekStr = game.czyWygrana() ? "WYGRANA! GRATULACJE!" : "KONIEC GRY";
        sf::Color naglowekKolor = game.czyWygrana() ? sf::Color::Green : sf::Color::Red;

        sf::Text naglowek(font, naglowekStr, 40);
        naglowek.setFillColor(naglowekKolor);
        naglowek.setPosition({270.f, 140.f});
        window.draw(naglowek);

        sf::Text wynikText(font, "Zdobyte punkty: " + std::to_string(game.getPunkty()), 28);
        wynikText.setFillColor(sf::Color::White);
        wynikText.setPosition({250.f, 240.f});
        window.draw(wynikText);

        sf::Text czasText(font, "Czas gry: " + std::to_string(game.getCzasSekundy()) + " s", 28);
        czasText.setFillColor(sf::Color::Yellow);
        czasText.setPosition({250.f, 290.f});
        window.draw(czasText);

        sf::Text powrot(font, "Nacisnij ENTER lub ESC, aby wrocic do menu", 20);
        powrot.setFillColor(sf::Color(180, 180, 180));
        powrot.setPosition({200.f, 400.f});
        window.draw(powrot);
    }

    window.display();
}
