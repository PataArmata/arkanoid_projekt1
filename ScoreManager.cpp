#include "ScoreManager.h"
#include <fstream>

void ScoreManager::saveScore(int nowyWynik, const std::string& filename) {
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

std::vector<int> ScoreManager::loadScores(const std::string& filename) {
    std::vector<int> wyniki;
    std::ifstream file(filename);
    if (!file.is_open()) return wyniki;

    int w;
    while (file >> w) {
        wyniki.push_back(w);
    }
    return wyniki;
}