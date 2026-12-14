#include <iostream>
#include <cassert>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"
#include "GameState.h"

void testKlocka() {
    Stone klocek({0.f, 0.f}, {50.f, 20.f}, 3);
    
    assert(klocek.getHP() == 3);
    assert(klocek.isDestroyed() == false);

    klocek.trafienie();
    assert(klocek.getHP() == 2);
    assert(klocek.isDestroyed() == false);

    klocek.trafienie();
    klocek.trafienie();
    assert(klocek.getHP() == 0);
    assert(klocek.isDestroyed() == true); 

    std::cout << "Testy klasy Stone zaliczone\n";
}

void testPilki() {
    Pilka pilka(100.f, 100.f, 5.f, -5.f, 10.f);
    
    pilka.move();
    assert(pilka.getX() == 105.f);
    assert(pilka.getY() == 95.f);

    Pilka pilkaPrzyScianie(5.f, 100.f, -5.f, 0.f, 10.f);
    pilkaPrzyScianie.collideWalls(800.f, 600.f);
    assert(pilkaPrzyScianie.getVx() == 5.f);

    std::cout << "Testy klasy Pilka zaliczone\n";
}

void testPaletki() {
    Paletka paletka(50.f, 550.f, 100.f, 20.f, 10.f);
    
    paletka.moveLeft();
    paletka.clampToBounds(800.f);
    assert(paletka.getX() == 50.f);

    std::cout << "Testy klasy Paletka zaliczone\n";
}

void testZapisuGry() {
    Paletka p1(200.f, 550.f, 100.f, 20.f, 8.f);
    Pilka b1(300.f, 400.f, 4.f, -4.f, 8.f);
    std::vector<Stone> bloki1;
    bloki1.emplace_back(sf::Vector2f(10.f, 20.f), sf::Vector2f(50.f, 20.f), 2);

    GameState gsZapis;
    gsZapis.capture(p1, b1, bloki1);
    assert(gsZapis.saveToFile("test_zapis.txt") == true);

    Paletka p2(0.f, 0.f, 100.f, 20.f, 8.f);
    Pilka b2(0.f, 0.f, 0.f, 0.f, 8.f);
    std::vector<Stone> bloki2;

    GameState gsOdczyt;
    assert(gsOdczyt.loadFromFile("test_zapis.txt") == true);
    gsOdczyt.apply(p2, b2, bloki2);

    assert(p2.getX() == 200.f);
    assert(b2.getX() == 300.f);
    assert(bloki2.size() == 1);
    assert(bloki2[0].getHP() == 2);

    std::cout << "Testy zapisu i odczytu zaliczone\n";
}

int main() {
    std::cout << "Uruchamianie testow jednostkowych...\n";
    
    testKlocka();
    testPilki();
    testPaletki();
    testZapisuGry();

    std::cout << "\nWSZYSTKIE TESTY ZAKONCZONE SUKCESEM\n";
    return 0;
}