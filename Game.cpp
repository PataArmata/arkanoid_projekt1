#include "Game.h"
#include <iostream>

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
    result = GameResult::InProgress;
    score.reset();
    timer.reset();
    ekrany.aktualizujHUD(0, 0);

    paletka.setPosition({400.f, 550.f});
    pilka.reset({400.f, 350.f}, {4.f, -4.f});

    board.reset(WIDTH);
}

void Game::finishGame(GameResult finalResult) {
    result = finalResult;
    ScoreManager::saveScore(score.getPoints(), "wyniki.txt");
    currentState = ScreenState::Summary;

    if (finalResult == GameResult::Wygrana) {
        std::cout << "WYGRANA! KONIEC GRY\n";
    } else {
        std::cout << "MISS! KONIEC GRY\n";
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
                            gs.apply(paletka, pilka, board.getBlocks());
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
                    gs.capture(paletka, pilka, board.getBlocks());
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
    if (result != GameResult::InProgress) return;

    timer.update(dt.asSeconds());

    paletka.update(WIDTH);
    pilka.move();
    collisionSystem.resolveBallWalls(pilka, WIDTH, HEIGHT);
    collisionSystem.resolveBallPaddle(pilka, paletka);

    for (auto& blok : board.getBlocks()) {
        if (collisionSystem.resolveBallBlock(pilka, blok)) {
            score.registerHit();
            break;
        }
    }

    ekrany.aktualizujHUD(score.getPoints(), timer.getSeconds());
    board.removeDestroyed();

    if (board.isEmpty()) {
        finishGame(GameResult::Wygrana);
        return;
    }

    if (pilka.getY() - pilka.getRadius() > HEIGHT) {
        finishGame(GameResult::Przegrana);
        return;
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
        board.draw(window);
        ekrany.rysujHUD(window);
    }
    else if (currentState == ScreenState::Scores) {
        ekrany.rysujWyniki(window, ostatnieWyniki);
    }
    else if (currentState == ScreenState::Summary) {
        ekrany.rysujPodsumowanie(window, czyWygrana(), score.getPoints(), timer.getSeconds());
    }

    window.display();
}
