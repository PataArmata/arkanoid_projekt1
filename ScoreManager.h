#pragma once
#include <vector>
#include <string>

class ScoreManager {
public:
    static void saveScore(int nowyWynik, const std::string& filename = "wyniki.txt");
    static std::vector<int> loadScores(const std::string& filename = "wyniki.txt");
};