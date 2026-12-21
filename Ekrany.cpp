#include "Ekrany.h"
#include <string>

Ekrany::Ekrany(sf::Font& f)
    : font(f),
      tekstPunkty(font, "Punkty: 0", 20),
      tekstCzas(font, "Czas: 0 s", 20)
{
    tekstPunkty.setFillColor(sf::Color::White);
    tekstPunkty.setPosition({15.f, 10.f});

    tekstCzas.setFillColor(sf::Color::Yellow);
    tekstCzas.setPosition({670.f, 10.f});
}

void Ekrany::aktualizujHUD(int punkty, int sekundy) {
    tekstPunkty.setString("Punkty: " + std::to_string(punkty));
    tekstCzas.setString("Czas: " + std::to_string(sekundy) + " s");
}

void Ekrany::rysujHUD(sf::RenderWindow& window) {
    window.draw(tekstPunkty);
    window.draw(tekstCzas);
}

void Ekrany::rysujWyniki(sf::RenderWindow& window, const std::vector<int>& wyniki) {
    sf::Text title(font, "OSTATNIE 5 WYNIKOW:", 32);
    title.setFillColor(sf::Color::Cyan);
    title.setPosition({220.f, 80.f});
    window.draw(title);

    if (wyniki.empty()) {
        sf::Text brak(font, "Brak zapisanych wynikow.", 24);
        brak.setFillColor(sf::Color::White);
        brak.setPosition({250.f, 200.f});
        window.draw(brak);
    } else {
        for (size_t i = 0; i < wyniki.size(); ++i) {
            std::string linia = std::to_string(i + 1) + ". " + std::to_string(wyniki[i]) + " pkt";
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

void Ekrany::rysujPodsumowanie(sf::RenderWindow& window, bool wygrana, int punkty, int sekundy) {
    std::string naglowekStr = wygrana ? "WYGRANA!" : "KONIEC GRY";
    sf::Color naglowekKolor = wygrana ? sf::Color::Green : sf::Color::Red;

    sf::Text naglowek(font, naglowekStr, 40);
    naglowek.setFillColor(naglowekKolor);
    naglowek.setPosition({220.f, 120.f});
    window.draw(naglowek);

    sf::Text wynikText(font, "Zdobyte punkty: " + std::to_string(punkty), 28);
    wynikText.setFillColor(sf::Color::White);
    wynikText.setPosition({260.f, 230.f});
    window.draw(wynikText);

    sf::Text czasText(font, "Czas gry: " + std::to_string(sekundy) + " s", 28);
    czasText.setFillColor(sf::Color::Yellow);
    czasText.setPosition({260.f, 290.f});
    window.draw(czasText);

    sf::Text powrot(font, "Nacisnij ENTER lub ESC, aby wrocic do menu", 20);
    powrot.setFillColor(sf::Color(180, 180, 180));
    powrot.setPosition({195.f, 430.f});
    window.draw(powrot);
}