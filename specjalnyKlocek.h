#pragma once
#include "klocek.h"

class KlocekZloty : public Klocek {
public:
    KlocekZloty(float x, float y, float szerokosc, float wysokosc, int hp);

    sf::Color kolor() const override;
    int punkty() const override;
    int typ() const override;
};