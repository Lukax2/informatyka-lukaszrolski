#include "paletka.h"

paletka::paletka(float x, float y, float szerokosc, float wysokosc, float szybkosc)
    : x(x), y(y), szerokosc(szerokosc), wysokosc(wysokosc), szybkosc(szybkosc)
{
    shape.setSize({szerokosc, wysokosc});
    shape.setOrigin({szerokosc / 2, wysokosc / 2});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::White);
}

void paletka::ruchLewo()
{
    x -= szybkosc;
    shape.setPosition({x, y});
}

void paletka::ruchPrawo()
{
    x += szybkosc;
    shape.setPosition({x, y});
}

void paletka::ograniczDoGranic(float szerokoscOkna)
{
    if (x - szerokosc / 2 < 0) {
        x = szerokosc / 2;
    }
    if (x + szerokosc / 2 > szerokoscOkna) {
        x = szerokoscOkna - szerokosc / 2;
    }
    shape.setPosition({x, y});
}

void paletka::rysuj(sf::RenderTarget& target) const
{
    target.draw(shape);
}

float paletka::WezX() const { return x; }
float paletka::wezY() const { return y; }
float paletka::wezWysokosc() const { return wysokosc; }
float paletka::wezSzerokosc() const { return szerokosc; }