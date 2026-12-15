#pragma once
#include <SFML/Graphics.hpp>

class Pilka {
private:
    float x;
    float y;
    float vx;
    float vy;
    float promien;
    sf::CircleShape shape;

public:
    Pilka(float x, float y, float vx, float vy, float promien);

    void ruch();
    void odbijX();
    void odbijY();
    void odbijOdScian(float szerokoscOkna);
    bool czySpadla(float wysokoscOkna) const;
    void rysuj(sf::RenderTarget& target) const;

    void ustawY(float nowyY);

    float wezX() const;
    float wezY() const;
    float wezVx() const;
    float wezVy() const;
    float wezPromien() const;
};