#include "klocek.h"

Klocek::Klocek(float x, float y, float szerokosc, float wysokosc, int hp) : x(x), y(y), hp(hp), szerokosc(szerokosc), wysokosc(wysokosc)
{
    shape.setPosition({x, y});
    shape.setSize({szerokosc, wysokosc});
    shape.setOutlineThickness(1.f);
    shape.setOutlineColor(sf::Color::Black);
    aktualizujKolor();
}

void Klocek::trafienie()
{
    if (hp > 0){
        hp--;
        aktualizujKolor();
    }
}

bool Klocek::czyZniszczony() const
{
    return hp <= 0;
}

void Klocek::aktualizujKolor()
{
    shape.setFillColor(kolor());
}

sf::Color Klocek::kolor() const
{
    switch (hp){
        case 1: return sf::Color::Red;
        case 2: return sf::Color::Green;
        case 3: return sf::Color::Blue;
        default: return sf::Color::Transparent;
    }
}

int Klocek::punkty() const
{
    return 1;
}

int Klocek::typ() const
{
    return 0;
}

void Klocek::rysuj(sf::RenderTarget& target) const
{
    if (!czyZniszczony()){
        target.draw(shape);
    }
}

float Klocek::wezX() const {return x;}
float Klocek::wezY() const {return y;}
float Klocek::wezSzerokosc() const {return szerokosc;}
float Klocek::wezWysokosc() const {return wysokosc;}
int Klocek::wezHp() const {return hp;}

sf::FloatRect Klocek::wezGranice() const
{
    return sf::FloatRect({x, y}, {szerokosc, wysokosc});
}