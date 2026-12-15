#include "kolizje.h"

bool Kolizje::pilkaPaletka(Pilka& pilka, const paletka& pal)
{
    float gora = pal.wezY() - pal.wezWysokosc() /2;
    float lewo = pal.WezX() - pal.wezSzerokosc() /2;
    float prawo = pal.WezX() + pal.wezSzerokosc() /2;

    bool poziomo = pilka.wezX() >= lewo && pilka.wezX() <= prawo;
    bool dotyka  = pilka.wezY() + pilka.wezPromien() >= gora && pilka.wezY() - pilka.wezPromien() < gora;
    bool opada   = pilka.wezVy() > 0;

    if (poziomo && dotyka && opada) {
        pilka.odbijY();
        pilka.ustawY(gora - pilka.wezPromien());
        return true;
    }
    return false;
}