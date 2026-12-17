#include "wyniki.h"
#include <fstream>

Wyniki::Wyniki(const std::string& nazwaPliku) : nazwaPliku(nazwaPliku)
{
}

void Wyniki::dopisz(int wynik)
{
    std::ofstream plik(nazwaPliku, std::ios::app);
    plik << wynik << '\n';
}

std::vector<int> Wyniki::wczytaj() const
{
    std::vector<int> wyniki;
    std::ifstream plik(nazwaPliku);

    int liczba;
    while (plik >> liczba) {
        wyniki.push_back(liczba);
    }
    return wyniki;
}