#pragma once

#include "pilka.h"
#include "paletka.h"

class Kolizje {
public:
    static bool pilkaPaletka(Pilka& pilka, const paletka& pal);
};