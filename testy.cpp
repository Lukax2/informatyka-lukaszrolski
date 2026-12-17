#include <iostream>
#include <fstream>
#include "pilka.h"
#include "paletka.h"
#include "klocek.h"
#include "kolizje.h"
#include "stanGry.h"
#include "wyniki.h"

int ileBledow = 0;

void sprawdz(bool warunek, const std::string& opis)
{
    if (warunek) {
        std::cout << "OK     " << opis << "\n";
    } else {
        std::cout << "BLAD   " << opis << "\n";
        ileBledow++;
    }
}

void testKlocek()
{
    //do zrobienia
}

void testPilka()
{
    //do zrobienia
}

void testPaletka()
{
    //do zrobienia
}

void testKolizje()
{
    //do zrobienia
}

void testStanGry()
{
    //do zrobienia
}

void testWyniki()
{
    //do zrobienia
}

int main()
{
    testKlocek();
    testPilka();
    testPaletka();
    testKolizje();
    testStanGry();
    testWyniki();

    if (ileBledow == 0)
        std::cout << "\nWszystkie testy przeszly.\n";
    else
        std::cout << "\nBledow: " << ileBledow << "\n";
    return ileBledow;
}