# Arkanoid (C++ / SFML 3)

Projekt zaliczeniowy implementujący klasyczną grę zręcznościową Arkanoid w języku C++ z wykorzystaniem biblioteki graficznej SFML 3.

## Funkcjonalności
- **Maszyna stanów (`enum class ScreenState`):** płynne przełączanie między menu głównym, rozgrywką, tablicą wyników oraz ekranem podsumowania.
- **Rozgrywka:** sterowanie paletką, fizyka odbić piłki od ścian, paletki i bloków (AABB), wielopoziomowe bloki (1–3 HP ze zmianą koloru), zliczanie punktów oraz czasu gry.
- **Zapis i odczyt stanu gry:** możliwość zapisania aktualnego postępu w trakcie rozgrywki (`F5` / `S`) do pliku `zapis.txt` oraz jego wczytania z menu.
- **Historia wyników:** automatyczny zapis 5 ostatnich wyników do pliku `wyniki.txt`.
- **Testy jednostkowe:** niezależny zestaw testów (`testy.cpp`) weryfikujący logikę klas bez uruchamiania okna graficznego.

## Architektura i paradygmaty obiektowe
- **Hermetyzacja:** pola klas (`App`, `Paletka`, `Pilka`, `Stone`, `Game`, `Menu`, `GameState`) są ukryte w sekcji `private`, a dostęp do nich odbywa się przez publiczny interfejs i gettery `const`.
- **Kompozycja:** klasa `App` zarządza oknem, menu i obiektem `Game`, natomiast klasa `Game` zarządza obiektami `Paletka`, `Pilka` oraz dynamicznym kontenerem bloków `std::vector<Stone>`.
- **Dziedziczenie:** klasa `Stone` dziedziczy publicznie po `sf::RectangleShape`.
- **Polimorfizm:** metody rysujące (`render`, `draw`) przyjmują referencję do klasy bazowej `sf::RenderTarget&`.
- **Dynamiczne zarządzanie pamięcią (RAII):** wykorzystanie `std::vector` wraz z `emplace_back` oraz idiomem `erase-remove_if` (z wyrażeniem lambda) do usuwania zniszczonych bloków.
- **Look-Up Table (LUT):** statyczna tablica `inline static const std::array` w `Stone` mapująca punkty życia bloku na jego kolor.

## Struktura plików
- `main.cpp` – minimalny punkt wejścia programu (inicjalizacja obiektu `App` i wywołanie `app.run()`).
- `App.h` / `App.cpp` – warstwa aplikacji zarządzająca oknem, maszyną stanów i główną pętlą gry (`processEvents -> update -> render`).
- `Game.h` / `Game.cpp` – główny kontroler rozgrywki, kolizji, punktacji i czasu.
- `Paletka.h` – logika ruchu i ograniczania pozycji paletki do krawędzi ekranu.
- `Pilka.h` – kinematyka piłki oraz detekcja kolizji ze ścianami, paletką i blokami.
- `Stone.h` – reprezentacja bloku dziedzicząca po `sf::RectangleShape` z systemem wytrzymałości (HP).
- `GameState.h` – serializacja/deserializacja stanu gry oraz obsługa tabeli wyników.
- `Menu.h` – obsługa i renderowanie menu startowego.
- `testy.cpp` – automatyczne testy jednostkowe logiki gry oparte na `assert`.

## Sterowanie
- **Menu:** `Strzałka w górę` / `Strzałka w dół` – wybór opcji, `Enter` – zatwierdzenie.
- **Rozgrywka:** `A` / `D` lub `Strzałka w lewo` / `Strzałka w prawo` – ruch paletki, `F5` / `S` – zapis gry, `Esc` – powrót do menu.

## Kompilacja (MinGW / g++ z SFML 3)
