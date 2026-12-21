#pragma once
#include <string>
#include <vector>

class Wyniki {
private:
    std::string nazwaPliku;

public:
    Wyniki(const std::string& nazwaPliku);

    void dopisz(int wynik);
    std::vector<int> wczytaj() const;

    std::string ostatnieJakoTekst(int ile) const;
};