# Arkanoid (C++ / SFML 3)

Projekt zaliczeniowy implementujący klasyczną grę zręcznościową **Arkanoid** w języku C++ z wykorzystaniem biblioteki graficznej **SFML 3**.

Projekt został zaprojektowany i zrefaktoryzowany zgodnie z zasadami programowania obiektowego (m.in. zasadą pojedynczej odpowiedzialności).

## Funkcjonalności
- **Pełna rozgrywka Arkanoid** – odbijanie piłki paletką, zbijanie klocków o różnej wytrzymałości (1–3 HP) oraz zliczanie punktów i czasu gry.
- **Menu główne** – nawigacja między opcjami: *Nowa gra*, *Wczytaj grę*, *Wyniki*, *Wyjście*.
- **Zapis i odczyt stanu gry** – możliwość zapisania aktualnej rozgrywki do pliku `zapis.txt` i późniejszego jej wczytania.
- **Historia wyników** – automatyczny zapis i wyświetlanie 5 ostatnich wyników z pliku `wyniki.txt`.
- **Ekran podsumowania** – wyświetlenie informacji o wygranej/przegranej, zdobytych punktach oraz czasie rozgrywki.
- **Testy jednostkowe** – zestaw testów opartych na `assert` w pliku `testy.cpp`.


## Architektura projektu
Projekt składa się z wyspecjalizowanych klas:

- **`main.cpp`** – punkt wejścia programu; tworzy obiekt `Game` i uruchamia główną pętlę `run()`.
- **`Game`** – główny kontroler aplikacji; zarządza oknem, pętlą gry, przełączaniem ekranów (`ScreenState`), stanem zakończenia rozgrywki (`GameResult`) oraz delegowaniem logiki do pozostałych klas.
- **`Board`** – zarządza kolekcją klocków (`std::vector<Stone>`): generowaniem planszy, resetowaniem, usuwaniem zniszczonych bloków (`erase-remove_if`) oraz rysowaniem.
- **`Stone`** – reprezentuje pojedynczy klocek (pozycja, rozmiar, kolor, liczba HP i reakcja na trafienie).
- **`Paletka`** – obsługuje ruch gracza w granicach okna oraz rysowanie paletki.
- **`Pilka`** – odpowiada wyłącznie za stan piłki (pozycja, prędkość, ruch, odbicia, reset i rysowanie), bez zależności od innych obiektów gry.
- **`CollisionSystem`** – zarządza wykrywaniem i rozwiązywaniem kolizji (piłka vs ściana, paletka, klocek).
- **`Score`** – przechowuje bieżący wynik w trakcie gry i określa zasady naliczania punktów.
- **`GameTimer`** – mierzy czas trwania rozgrywki na podstawie `dt` i zwraca pełne sekundy.
- **`ScoreManager`** – klasa ze statycznymi metodami obsługująca zapis i odczyt 5 ostatnich wyników w pliku `wyniki.txt`.
- **`GameState`** – odpowiada za zapis i wczytywanie stanu paletki, piłki i klocków (`zapis.txt`).
- **`Ekrany`** – warstwa wyświetlania napisów na ekranie (punkty i czas), tabeli wyników oraz ekranu podsumowania.
- **`Menu`** – obsługa i rysowanie menu głównego.

## Wymagania i uruchomienie
- Kompilator C++ (np. GCC / MinGW-w64)
- Biblioteka **SFML 3.1.0**
- Plik czcionki `arial.ttf` w katalogu uruchomieniowym projektu
