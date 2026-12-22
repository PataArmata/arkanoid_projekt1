#include "Board.h"
#include <algorithm>

void Board::generate(float width) {
    const int ILOSC_KOLUMN = 8;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (width - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    blocks.reserve(ILOSC_KOLUMN * ILOSC_WIERSZY);

    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;

            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            blocks.emplace_back(
                sf::Vector2f(posX, posY),
                sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y),
                L
            );
        }
    }
}

void Board::reset(float width) {
    blocks.clear();
    generate(width);
}

void Board::removeDestroyed() {
    blocks.erase(
        std::remove_if(blocks.begin(), blocks.end(),
                       [](const Stone& blok) { return blok.isDestroyed(); }),
        blocks.end()
    );
}

bool Board::isEmpty() const {
    return blocks.empty();
}

void Board::draw(sf::RenderTarget& target) const {
    for (const auto& blok : blocks) {
        blok.draw(target);
    }
}

std::vector<Stone>& Board::getBlocks() {
    return blocks;
}

const std::vector<Stone>& Board::getBlocks() const {
    return blocks;
}