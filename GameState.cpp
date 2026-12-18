#include "GameState.h"
#include <fstream>

void GameState::capture(const Paletka& p, const Pilka& b, const std::vector<Stone>& stones) {
    paddlePosition = {p.getX(), p.getY()};
    ballPosition = {b.getX(), b.getY()};
    ballVelocity = {b.getVx(), b.getVy()};

    blocks.clear();
    for (const auto& s : stones) {
        if (!s.isDestroyed()) {
            blocks.push_back({s.getPosition().x, s.getPosition().y, s.getHP()});
        }
    }
}

bool GameState::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) return false;

    file << "Paletka " << paddlePosition.x << " " << paddlePosition.y << "\n";
    file << "Pilka " << ballPosition.x << " " << ballPosition.y << " "
         << ballVelocity.x << " " << ballVelocity.y << "\n";
    file << "Liczba_blokow " << blocks.size() << "\n";

    for (const auto& block : blocks) {
        file << block.x << " " << block.y << " " << block.hp << "\n";
    }

    file.close();
    return true;
}

bool GameState::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return false;

    std::string label;

    if (!(file >> label >> paddlePosition.x >> paddlePosition.y)) {
        return false;
    }

    if (!(file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y)) {
        return false;
    }

    int blocksCount = 0;
    if (!(file >> label >> blocksCount)) {
        return false;
    }

    blocks.clear();
    for (int i = 0; i < blocksCount; ++i) {
        float x, y;
        int hp;
        if (file >> x >> y >> hp) {
            blocks.push_back({x, y, hp});
        }
    }

    file.close();
    return true;
}

void GameState::apply(Paletka& p, Pilka& b, std::vector<Stone>& stones, sf::Vector2f blockSize) const {
    p.setPosition(paddlePosition);
    b.reset(ballPosition, ballVelocity);

    if (!stones.empty()) {
        blockSize = stones[0].getSize();
    }

    stones.clear();
    for (const auto& data : blocks) {
        stones.emplace_back(sf::Vector2f(data.x, data.y), blockSize, data.hp);
    }
}

void GameState::saveScore(int nowyWynik, const std::string& filename) {
    std::vector<int> wyniki = loadScores(filename);
    wyniki.push_back(nowyWynik);

    if (wyniki.size() > 5) {
        wyniki.erase(wyniki.begin());
    }

    std::ofstream file(filename);
    if (!file.is_open()) return;

    for (size_t i = 0; i < wyniki.size(); i++) {
        file << wyniki[i] << "\n";
    }
}

std::vector<int> GameState::loadScores(const std::string& filename) {
    std::vector<int> wyniki;
    std::ifstream file(filename);
    if (!file.is_open()) return wyniki;

    int w;
    while (file >> w) {
        wyniki.push_back(w);
    }
    return wyniki;
}