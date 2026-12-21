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

std::string Wyniki::ostatnieJakoTekst(int ile) const
{
    std::vector<int> wszystkie = wczytaj();
    std::string tekst;

    int start = 0;
    if ((int)wszystkie.size() > ile)
        start = (int)wszystkie.size() - ile;

    for (int i = start; i < (int)wszystkie.size(); i++) {
        tekst += std::to_string(wszystkie[i]) + "\n";
    }
    return tekst;
}