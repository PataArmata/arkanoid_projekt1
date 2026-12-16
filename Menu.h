#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>

#define MAX_LICZBA_POZIOMOW 4

class Menu
{
private:
    sf::Font font;
    std::vector<sf::Text> menu;
    int selectedItem = 0;

public:
    Menu(float width, float height);
    ~Menu() {};
    void przesunG();
    void przesunD();
    int getSelectedItem() const { return selectedItem; }
    void draw(sf::RenderWindow &window);
};

inline Menu::Menu(float width, float height)
{
    if (!font.openFromFile("arial.ttf"))
    {
        std::cerr << "BLAD - Nie udalo sie zaladowac czcionki\n";
        return;
    }

    menu.reserve(MAX_LICZBA_POZIOMOW);

    menu.emplace_back(font, "Nowa gra", 36);
    menu[0].setFillColor(sf::Color::Cyan);
    menu[0].setStyle(sf::Text::Bold);
    menu[0].setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 1.f));

    menu.emplace_back(font, "Wczytaj gre", 36);
    menu[1].setFillColor(sf::Color::White);
    menu[1].setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 2.f));

    menu.emplace_back(font, "Ostatnie wyniki", 36);
    menu[2].setFillColor(sf::Color::White);
    menu[2].setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 3.f));

    menu.emplace_back(font, "Wyjscie", 36);
    menu[3].setFillColor(sf::Color::White);
    menu[3].setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 4.f));
}

inline void Menu::draw(sf::RenderWindow &window)
{
    for (size_t i = 0; i < menu.size(); i++)
    {
        window.draw(menu[i]);
    }
}

inline void Menu::przesunG()
{
    if (menu.empty()) return;
    menu[selectedItem].setFillColor(sf::Color::White);
    menu[selectedItem].setStyle(sf::Text::Regular);
    selectedItem--;
    if (selectedItem < 0)
        selectedItem = static_cast<int>(menu.size()) - 1;
    menu[selectedItem].setFillColor(sf::Color::Cyan);
    menu[selectedItem].setStyle(sf::Text::Bold);
}

inline void Menu::przesunD()
{
    if (menu.empty()) return;
    menu[selectedItem].setFillColor(sf::Color::White);
    menu[selectedItem].setStyle(sf::Text::Regular);
    selectedItem++;
    if (selectedItem >= static_cast<int>(menu.size()))
        selectedItem = 0;
    menu[selectedItem].setFillColor(sf::Color::Cyan);
    menu[selectedItem].setStyle(sf::Text::Bold);
}
