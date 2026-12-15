#pragma once

#include <SFML/Graphics.hpp>

class paletka {
private:
    float x;
    float y;
    float szerokosc;
    float wysokosc;
    float szybkosc;
    sf::RectangleShape shape;

public:
    paletka(float x, float y, float szerokosc, float wysokosc, float szybkosc);
    void ruchLewo();
    void ruchPrawo();
    void ograniczDoGranic(float szerokoscOkna);
    void rysuj(sf::RenderTarget& target) const;

    float WezX() const;
    float wezY() const;
    float wezWysokosc() const;
    float wezSzerokosc() const;
};