// Testy jednostkowe. Kazdy test: Arrange - Act - Assert.
#undef NDEBUG
#include <cassert>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <map>
#include <string>

#include "gra.h"
#include "kolizje.h"
#include "menu.h"
#include "specjalnyKlocek.h"
#include "wyniki.h"

// dane testowe
Pilka przykladowaPilka()
{
    return Pilka(400.f, 300.f, 4.f, 3.f, 8.f);
}

paletka przykladowaPaletka()
{
    return paletka(400.f, 550.f, 100.f, 20.f, 8.f);
}

// Pilka 
void test_pilka_ruch()
{
    Pilka p = przykladowaPilka();

    p.ruch();

    assert(p.wezX() == 404.f);
    assert(p.wezY() == 303.f);
}

void test_pilka_sciany()
{
    // parametryzacja przypadkwo
    struct Przypadek { float x, y, vx, vy, oczekiwaneVx, oczekiwaneVy; };
    const Przypadek przypadki[] = {
        {  2.f, 300.f, -4.f,  3.f,  4.f,  3.f},   // lewa sciana
        {799.f, 300.f,  4.f,  3.f, -4.f,  3.f},   // prawa sciana
        {400.f,   5.f,  4.f, -3.f,  4.f,  3.f},   // gorna sciana
        {  2.f,   5.f, -4.f, -3.f,  4.f,  3.f},   // naroznik
        {400.f, 300.f,  4.f,  3.f,  4.f,  3.f},   // srodek: bez odbicia
    };

    for (const auto& t : przypadki) {
        Pilka p(t.x, t.y, t.vx, t.vy, 8.f);

        p.odbijOdScian(800.f);

        assert(p.wezVx() == t.oczekiwaneVx);
        assert(p.wezVy() == t.oczekiwaneVy);
    }
}

void test_pilka_spadla()
{
    Pilka naEkranie(400.f, 300.f, 0.f, 3.f, 8.f);
    Pilka podEkranem(400.f, 700.f, 0.f, 3.f, 8.f);

    assert(!naEkranie.czySpadla(600.f));
    assert(podEkranem.czySpadla(600.f));
}

//  paletka 
void test_paletka_ruch()
{
    paletka p = przykladowaPaletka();

    p.ruchLewo();
    assert(p.WezX() == 392.f);

    p.ruchPrawo();
    p.ruchPrawo();
    assert(p.WezX() == 408.f);
}

void test_paletka_granice()
{
    paletka lewa(10.f, 550.f, 100.f, 20.f, 8.f);
    paletka prawa(790.f, 550.f, 100.f, 20.f, 8.f);

    lewa.ograniczDoGranic(800.f);
    prawa.ograniczDoGranic(800.f);

    assert(lewa.WezX() == 50.f);
    assert(prawa.WezX() == 750.f);
}

//  Klocek 
void test_klocek_trafienie()
{
    Klocek k(0.f, 0.f, 100.f, 20.f, 2);

    k.trafienie();
    assert(k.wezHp() == 1);
    assert(!k.czyZniszczony());

    k.trafienie();
    k.trafienie();                 // zniszczony klocek za trzecim hitem
    assert(k.wezHp() == 0);
    assert(k.czyZniszczony());
}

void test_klocek_zloty()
{
    KlocekZloty zloty(0.f, 0.f, 100.f, 20.f, 3);
    Klocek& jakoZwykly = zloty;    // polimorfizm przez klase bazowa

    assert(jakoZwykly.punkty() == 5);
    assert(jakoZwykly.typ() == 1);
}

//  Kolizje 
void test_kolizja_paletka()
{
    paletka pal = przykladowaPaletka();
    Pilka trafia(400.f, 535.f, 0.f, 3.f, 8.f);
    Pilka obok(100.f, 535.f, 0.f, 3.f, 8.f);

    assert(Kolizje::pilkaPaletka(trafia, pal));
    assert(trafia.wezVy() < 0);
    assert(!Kolizje::pilkaPaletka(obok, pal));
}

void test_kolizja_klocek()
{
    Klocek klocek(100.f, 100.f, 100.f, 20.f, 2);
    Pilka trafia(150.f, 122.f, 0.f, -3.f, 8.f);

    assert(Kolizje::pilkaKlocek(trafia, klocek));
    assert(klocek.wezHp() == 1);
    assert(trafia.wezVy() > 0);
}

//  Gra 
void test_gra_nowa()
{
    Gra gra;

    StanGry stan = gra.capture();

    int zlote = 0;
    for (const auto& b : stan.bloki)
        if (b.typ == 1)
            zlote++;

    assert(stan.bloki.size() == 42);
    assert(zlote == 3);
    assert(gra.wezWynik() == 0);
    assert(!gra.czyKoniec());
}

void test_gra_aktualizacja()
{
    Gra gra;
    StanWejscia wejscie;
    wejscie.lewo = true;

    gra.aktualizuj(wejscie);       // jedna klatka, bez klawy i okna

    StanGry stan = gra.capture();
    assert(stan.paletkaX == 392.f);
    assert(stan.pilkaX == 404.f);
    assert(stan.pilkaY == 403.f);
}

void test_gra_zapis_i_odczyt()
{
    Gra gra;
    StanGry stan = gra.capture();
    stan.wynik = 17;
    stan.paletkaX = 200.f;

    gra.restore(stan);

    assert(gra.wezWynik() == 17);
    assert(gra.capture().paletkaX == 200.f);
    assert(gra.capture().bloki.size() == 42);
    assert(gra.capture().bloki[0].typ == 1);

    gra.reset();
    assert(gra.wezWynik() == 0);
}

void test_gra_koniec()
{
    Gra gra;

    StanGry bezKlockow = gra.capture();
    bezKlockow.bloki.clear();
    gra.restore(bezKlockow);
    assert(gra.czyKoniec());       // wygrana

    gra.reset();
    StanGry pilkaNaDole = gra.capture();
    pilkaNaDole.pilkaY = 700.f;
    gra.restore(pilkaNaDole);
    assert(gra.czyKoniec());       // przegrana
}

// ---------- Menu ----------
void test_menu_nawigacja()
{
    Menu menu(800.f, 600.f);
    assert(menu.getOpcja() == Opcja::NowaGra);

    menu.przesunG();               // z pierwszej na ostatnia
    assert(menu.getOpcja() == Opcja::Wyjscie);

    menu.przesunD();               // z ostatniej na pierwsza
    assert(menu.getOpcja() == Opcja::NowaGra);
}

//  pliki 
void test_stan_gry_plik()
{
    StanGry zapis;
    zapis.wynik = 30;
    zapis.paletkaX = 250.f;
    zapis.bloki.push_back({10.f, 20.f, 3, 1});

    assert(zapis.saveToFile("test_zapis.txt"));

    StanGry odczyt;
    assert(odczyt.loadFromFile("test_zapis.txt"));
    assert(odczyt.wynik == 30);
    assert(odczyt.paletkaX == 250.f);
    assert(odczyt.bloki.size() == 1);
    assert(odczyt.bloki[0].typ == 1);
    assert(!odczyt.loadFromFile("nie_ma_takiego_pliku.txt"));
}

void test_wyniki_plik()
{
    std::ofstream("test_wyniki.txt").close();    // pusty plik na start
    Wyniki wyniki("test_wyniki.txt");

    wyniki.dopisz(10);
    wyniki.dopisz(50);

    assert(wyniki.wczytaj().size() == 2);
    assert(wyniki.ostatnieJakoTekst(1) == "50\n");
}

//  uruchamianie 
int main(int argc, char* argv[])
{
    const std::map<std::string, void (*)()> testy = {
        {"pilka_ruch", test_pilka_ruch},
        {"pilka_sciany", test_pilka_sciany},
        {"pilka_spadla", test_pilka_spadla},
        {"paletka_ruch", test_paletka_ruch},
        {"paletka_granice", test_paletka_granice},
        {"klocek_trafienie", test_klocek_trafienie},
        {"klocek_zloty", test_klocek_zloty},
        {"kolizja_paletka", test_kolizja_paletka},
        {"kolizja_klocek", test_kolizja_klocek},
        {"gra_nowa", test_gra_nowa},
        {"gra_aktualizacja", test_gra_aktualizacja},
        {"gra_zapis_i_odczyt", test_gra_zapis_i_odczyt},
        {"gra_koniec", test_gra_koniec},
        {"menu_nawigacja", test_menu_nawigacja},
        {"stan_gry_plik", test_stan_gry_plik},
        {"wyniki_plik", test_wyniki_plik},
    };

    if (argc != 2 || testy.count(argv[1]) == 0) {
        std::cout << "Uzycie: testy <nazwa_testu>\n";
        return 1;
    }

    testy.at(argv[1])();
    return 0;
}