#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Game.h"
#include "Menu.h"
#include "GameState.h"

enum class ScreenState {
    Menu,
    Playing,
    Scores,
    Summary,
    Exit
};

class App {
private:
    sf::RenderWindow window;
    sf::Font font;
    Menu menu;
    Game game;
    ScreenState currentState;
    sf::Clock clock;
    std::vector<int> ostatnieWyniki;

    void processEvents();
    void update(sf::Time dt);
    void render();

public:
    App();
    void run();
};