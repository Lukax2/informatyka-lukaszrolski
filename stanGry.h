#pragma once
#include <string>
#include <vector>

struct BlockData {
    float x, y;
    int hp;
    int typ = 0;
};

struct StanGry {
    int wynik = 0;
    float paletkaX = 0;
    float pilkaX = 0, pilkaY = 0, vx = 0, vy = 0;
    std::vector<BlockData> bloki;

    bool saveToFile(const std::string& plik) const;
    bool loadFromFile(const std::string& plik);
};