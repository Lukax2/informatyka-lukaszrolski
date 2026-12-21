#pragma once
#include <SFML/Graphics.hpp>

class Klocek{
private:
    float x;
    float y;
    int hp;
    float szerokosc;
    float wysokosc;
    sf::RectangleShape shape;

protected:
    void aktualizujKolor();

public:
    Klocek(float x, float y, float szerokosc, float wysokosc, int hp);
    virtual ~Klocek() = default;

    void trafienie();
    bool czyZniszczony() const;

    void rysuj(sf::RenderTarget& target) const;

    float wezX() const;
    float wezY() const;
    float wezSzerokosc() const;
    float wezWysokosc() const;
    int wezHp() const;

    sf::FloatRect wezGranice() const;

    virtual sf::Color kolor() const;
    virtual int punkty() const;
    virtual int typ() const;
};