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
    Klocek k(0.f, 0.f, 100.f, 20.f, 2);
    sprawdz(!k.czyZniszczony(), "klocek z 2 HP nie jest zniszczony");

    k.trafienie();
    sprawdz(k.wezHp() == 1, "trafienie zmniejsza HP o 1");
    sprawdz(!k.czyZniszczony(), "klocek z 1 HP nadal istnieje");

    k.trafienie();
    sprawdz(k.czyZniszczony(), "klocek z 0 HP jest zniszczony");

    k.trafienie();
    sprawdz(k.wezHp() == 0, "HP nie spada ponizej 0");
}


void testPilka()
{
    Pilka p(100.f, 100.f, 4.f, 3.f, 8.f);
    p.ruch();
    sprawdz(p.wezX() == 104.f && p.wezY() == 103.f, "ruch przesuwa pilke o predkosc");

    p.odbijX();
    sprawdz(p.wezVx() == -4.f, "odbijX odwraca vx");
    p.odbijY();
    sprawdz(p.wezVy() == -3.f, "odbijY odwraca vy");

    Pilka lewa(2.f, 100.f, -4.f, 0.f, 8.f);
    lewa.odbijOdScian(800.f);
    sprawdz(lewa.wezVx() == 4.f, "odbicie od lewej sciany");

    Pilka prawa(799.f, 100.f, 4.f, 0.f, 8.f);
    prawa.odbijOdScian(800.f);
    sprawdz(prawa.wezVx() == -4.f, "odbicie od prawej sciany");

    Pilka spadla(100.f, 700.f, 0.f, 3.f, 8.f);
    sprawdz(spadla.czySpadla(600.f), "pilka pod ekranem spadla");
    Pilka naEkranie(100.f, 300.f, 0.f, 3.f, 8.f);
    sprawdz(!naEkranie.czySpadla(600.f), "pilka na ekranie nie spadla");
}

void testPaletka()
{
    paletka p(400.f, 550.f, 100.f, 20.f, 8.f);
    p.ruchLewo();
    sprawdz(p.WezX() == 392.f, "ruchLewo przesuwa o szybkosc");
    p.ruchPrawo();
    p.ruchPrawo();
    sprawdz(p.WezX() == 408.f, "ruchPrawo przesuwa o szybkosc");

    paletka przyScianie(10.f, 550.f, 100.f, 20.f, 8.f);
    przyScianie.ograniczDoGranic(800.f);
    sprawdz(przyScianie.WezX() == 50.f, "paletka nie wychodzi za lewa krawedz");

    paletka przyPrawej(790.f, 550.f, 100.f, 20.f, 8.f);
    przyPrawej.ograniczDoGranic(800.f);
    sprawdz(przyPrawej.WezX() == 750.f, "paletka nie wychodzi za prawa krawedz");
}

void testKolizje()
{
    paletka pal(400.f, 550.f, 100.f, 20.f, 8.f);

    Pilka trafia(400.f, 535.f, 0.f, 3.f, 8.f);
    sprawdz(Kolizje::pilkaPaletka(trafia, pal), "pilka spadajaca na paletke jest wykryta");
    sprawdz(trafia.wezVy() < 0, "po odbiciu od paletki pilka leci w gore");

    Pilka obok(100.f, 535.f, 0.f, 3.f, 8.f);
    sprawdz(!Kolizje::pilkaPaletka(obok, pal), "pilka obok paletki nie odbija sie");

    Klocek klocek(100.f, 100.f, 100.f, 20.f, 2);
    Pilka naKlocek(150.f, 122.f, 0.f, -3.f, 8.f);
    sprawdz(Kolizje::pilkaKlocek(naKlocek, klocek), "pilka uderzajaca w klocek jest wykryta");
    sprawdz(klocek.wezHp() == 1, "uderzenie zabiera klocku 1 HP");
    sprawdz(naKlocek.wezVy() > 0, "pilka odbija sie od dolu klocka");

    Pilka daleko(500.f, 400.f, 0.f, -3.f, 8.f);
    sprawdz(!Kolizje::pilkaKlocek(daleko, klocek), "pilka daleko od klocka nie koliduje");
}

void testStanGry()
{
    StanGry zapis;
    zapis.wynik = 30;
    zapis.paletkaX = 250.f;
    zapis.pilkaX = 100.f;
    zapis.pilkaY = 200.f;
    zapis.vx = 4.f;
    zapis.vy = -3.f;
    zapis.bloki.push_back({10.f, 20.f, 3});
    zapis.bloki.push_back({30.f, 40.f, 1});

    sprawdz(zapis.saveToFile("test_zapis.txt"), "zapis stanu do pliku sie udaje");

    StanGry odczyt;
    sprawdz(odczyt.loadFromFile("test_zapis.txt"), "odczyt stanu z pliku sie udaje");
    sprawdz(odczyt.wynik == 30, "wynik zgadza sie po odczycie");
    sprawdz(odczyt.paletkaX == 250.f, "paletka zgadza sie po odczycie");
    sprawdz(odczyt.vy == -3.f, "predkosc pilki zgadza sie po odczycie");
    sprawdz(odczyt.bloki.size() == 2, "liczba klockow zgadza sie po odczycie");
    sprawdz(odczyt.bloki[1].hp == 1, "HP klocka zgadza sie po odczycie");

    StanGry brak;
    sprawdz(!brak.loadFromFile("nie_ma_takiego_pliku.txt"), "brak pliku zwraca blad");
}

void testWyniki()
{
    std::ofstream wyczysc("test_wyniki.txt");
    wyczysc.close();
    Wyniki w("test_wyniki.txt");

    sprawdz(w.wczytaj().empty(), "pusty plik daje pusta liste wynikow");

    w.dopisz(10);
    w.dopisz(50);
    std::vector<int> lista = w.wczytaj();
    sprawdz(lista.size() == 2, "dwa dopisane wyniki sa na liscie");
    sprawdz(lista[0] == 10 && lista[1] == 50, "wyniki sa w kolejnosci dopisywania");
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
