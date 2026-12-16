#pragma once
#include "klocek.h"
#include "pilka.h"
#include "paletka.h"

class Kolizje {
public:
    static bool pilkaPaletka(Pilka& pilka, const paletka& pal);
    static bool pilkaKlocek(Pilka& pilka, Klocek& klocek);
};