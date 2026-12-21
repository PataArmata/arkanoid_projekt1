#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class Ekrany {
private:
    sf::Font& font;
    sf::Text tekstPunkty;
    sf::Text tekstCzas;

public:
    Ekrany(sf::Font& f);

    void aktualizujHUD(int punkty, int sekundy);
    void rysujHUD(sf::RenderWindow& window);
    void rysujWyniki(sf::RenderWindow& window, const std::vector<int>& wyniki);
    void rysujPodsumowanie(sf::RenderWindow& window, bool wygrana, int punkty, int sekundy);
};