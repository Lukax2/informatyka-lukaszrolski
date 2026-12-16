#include "klocek.h"

Klocek::Klocek(float x, float y, float szerokosc, float wysokosc, int hp) : x(x), y(y), szerokosc(szerokosc), wysokosc(wysokosc), hp(hp)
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
    switch (hp){
        case 0: shape.setFillColor(sf::Color::Transparent); break;
        case 1: shape.setFillColor(sf::Color::Red); break;
        case 2: shape.setFillColor(sf::Color::Green); break;
        case 3: shape.setFillColor(sf::Color::Blue); break;
    }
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