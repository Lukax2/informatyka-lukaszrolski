
#include "pilka.h"

Pilka::Pilka(float x, float y, float vx, float vy, float promien)
    : x(x), y(y), vx(vx), vy(vy), promien(promien)
{
    shape.setRadius(promien);
    shape.setOrigin({promien, promien});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::White);
}

void Pilka::ruch()
{
    x += vx;
    y += vy;
    shape.setPosition({x, y});
}

void Pilka::odbijX()
{
    vx = -vx;
}

void Pilka::odbijY()
{
    vy = -vy;
}

void Pilka::odbijOdScian(float szerokoscOkna)
{
    if (x - promien <= 0) {
        x = promien;
        vx = -vx;
    }
    if (x + promien >= szerokoscOkna) {
        x = szerokoscOkna - promien;
        vx = -vx;
    }
    if (y - promien <= 0) {
        y = promien;
        vy = -vy;
    }
    shape.setPosition({x, y});
}

bool Pilka::czySpadla(float wysokoscOkna) const
{
    return y - promien > wysokoscOkna;
}

void Pilka::rysuj(sf::RenderTarget& target) const
{
    target.draw(shape);
}

float Pilka::wezX() const { return x; }
float Pilka::wezY() const { return y; }
float Pilka::wezVx() const { return vx; }
float Pilka::wezVy() const { return vy; }
float Pilka::wezPromien() const { return promien; }

void Pilka::ustawY(float nowyY)
{
    y = nowyY;
    shape.setPosition({x,y});
}