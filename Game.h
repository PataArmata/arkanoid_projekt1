#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Paletka.h"
#include "Pilka.h"
#include "Menu.h"
#include "GameState.h"
#include "Ekrany.h"
#include "ScoreManager.h"
#include "Board.h"
#include "Score.h"
#include "GameTimer.h"
#include "CollisionSystem.h"

enum class ScreenState {
    Menu,
    Playing,
    Scores,
    Summary,
    Exit
};

enum class GameResult {
    InProgress,
    Wygrana,
    Przegrana
};

class Game {
private:
    float WIDTH = 800.f;
    float HEIGHT = 600.f;

    sf::RenderWindow window;
    sf::Clock clock;
    Menu menu;
    ScreenState currentState;
    GameResult result = GameResult::InProgress;
    std::vector<int> ostatnieWyniki;

    Paletka paletka;
    Pilka pilka;
    Board board;
    Score score;
    GameTimer timer;
    CollisionSystem collisionSystem;

    sf::Font font;
    Ekrany ekrany;

    void processEvents();
    void update(sf::Time dt);
    void render();
    void finishGame(GameResult finalResult);

public:
    Game();
    void run();
    void reset();

    bool isGameOver() const { return result != GameResult::InProgress; }
    bool czyWygrana() const { return result == GameResult::Wygrana; }
    int getPunkty() const { return score.getPoints(); }
    int getCzasSekundy() const { return timer.getSeconds(); }
};
