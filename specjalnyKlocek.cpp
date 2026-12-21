#include "specjalnyKlocek.h"

KlocekZloty::KlocekZloty(float x, float y, float szerokosc, float wysokosc, int hp)
    : Klocek(x, y, szerokosc, wysokosc, hp)
{
    aktualizujKolor();
}

sf::Color KlocekZloty::kolor() const
{
    if (wezHp() >= 2)
        return sf::Color(255, 200, 0);
    if (wezHp() == 1)
        return sf::Color(255, 235, 130);
    return sf::Color::Transparent;
}

int KlocekZloty::punkty() const
{
    return 5;
}

int KlocekZloty::typ() const
{
    return 1;
}