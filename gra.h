#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "paletka.h"
#include "pilka.h"
#include "klocek.h"
#include "sterowanie.h"
#include "stanGry.h"

class Gra {
private:
    paletka p;
    Pilka pilka;
    std::vector<std::unique_ptr<Klocek>> klocki;

    void zbudujKlocki();
    std::unique_ptr<Klocek> stworzKlocek(int typ, float x, float y, int hp) const;

    int wynik = 0;

public:
    Gra();

    void reset();
    void aktualizuj(const StanWejscia& wejscie);
    bool czyKoniec() const;
    void rysuj(sf::RenderTarget& target) const;

    StanGry capture() const;
    void restore(const StanGry& stan);

    int wezWynik() const;
};