#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Stone.h"

class Board {
private:
    std::vector<Stone> blocks;

public:
    void generate(float width);
    void reset(float width);
    void removeDestroyed();
    bool isEmpty() const;
    void draw(sf::RenderTarget& target) const;

    std::vector<Stone>& getBlocks();
    const std::vector<Stone>& getBlocks() const;
};