#include "stanGry.h"
#include <fstream>

bool StanGry::saveToFile(const std::string& plik) const
{
    std::ofstream file(plik);
    if (!file)
        return false;
        
    file << wynik << '\n';
    file << paletkaX << '\n';
    file << pilkaX << ' ' << pilkaY << ' ' << vx << ' ' << vy << '\n';
    file << bloki.size() << '\n';
    for (const auto& b : bloki)
        file << b.x << ' ' << b.y << ' ' << b.hp << ' ' << b.typ << '\n';
    return true;
}

bool StanGry::loadFromFile(const std::string& plik)
{
    std::ifstream file(plik);
    std::size_t ile = 0;
    if (!(file >> wynik >> paletkaX >> pilkaX >> pilkaY >> vx >> vy >> ile))
        return false;

    bloki.clear();
    BlockData b;
    for (std::size_t i = 0; i < ile; i++) {
        if (!(file >> b.x >> b.y >> b.hp >> b.typ))
            return false;
        bloki.push_back(b);
    }
    return true;
}