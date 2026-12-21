#include "gra.h"
#include "kolizje.h"
#include "specjalnyKlocek.h"

Gra::Gra()
    : p(400.f, 550.f, 100.f, 20.f, 8.f),
      pilka(400.f, 400.f, 4.f, 3.f, 8.f)
{
    zbudujKlocki();
}

void Gra::reset()
{
    p = paletka(400.f, 550.f, 100.f, 20.f, 8.f);
    pilka = Pilka(400.f, 400.f, 4.f, 3.f, 8.f);
    zbudujKlocki();
    wynik = 0;
}

void Gra::zbudujKlocki()
{
    klocki.clear();
    for (int w = 0; w < 7; w++) {
        for (int k = 0; k < 6; k++) {
            int hp = (w < 1) ? 3 : (w < 3) ? 2 : 1;
            int typ = (w == 0 && k % 2 == 0) ? 1 : 0;
            klocki.push_back(stworzKlocek(typ, k * 134.f, 50.f + w * 27.f, hp));
        }
    }
}

void Gra::aktualizuj(const StanWejscia& wejscie)
{
    if (wejscie.lewo)
        p.ruchLewo();
    if (wejscie.prawo)
        p.ruchPrawo();
    p.ograniczDoGranic(800.f);

    pilka.ruch();
    pilka.odbijOdScian(800.f);
    Kolizje::pilkaPaletka(pilka, p);

    for (std::size_t i = 0; i < klocki.size(); i++) {
        if (Kolizje::pilkaKlocek(pilka, *klocki[i])) {
            wynik += klocki[i]->punkty();
            if (klocki[i]->czyZniszczony())
                klocki.erase(klocki.begin() + i);   // unique_ptr sam zwalnia pamiec
            break;
        }
    }
}

std::unique_ptr<Klocek> Gra::stworzKlocek(int typ, float x, float y, int hp) const
{
    if (typ == 1)
        return std::make_unique<KlocekZloty>(x, y, 130.f, 25.f, hp);
    return std::make_unique<Klocek>(x, y, 130.f, 25.f, hp);
}

bool Gra::czyKoniec() const
{
    return pilka.czySpadla(600.f) || klocki.empty();
}

void Gra::rysuj(sf::RenderTarget& target) const
{
    p.rysuj(target);
    pilka.rysuj(target);
    for (const auto& klocek : klocki) {
        klocek->rysuj(target);
    }
}

StanGry Gra::capture() const
{
    StanGry stan;
    stan.wynik = wynik;
    stan.paletkaX = p.WezX();
    stan.pilkaX = pilka.wezX();
    stan.pilkaY = pilka.wezY();
    stan.vx = pilka.wezVx();
    stan.vy = pilka.wezVy();

    for (const auto& klocek : klocki) {
        stan.bloki.push_back({klocek->wezX(), klocek->wezY(), klocek->wezHp(), klocek->typ()});
    }
    return stan;
}

void Gra::restore(const StanGry& stan)
{
    wynik = stan.wynik;
    p = paletka(stan.paletkaX, 550.f, 100.f, 20.f, 8.f);
    pilka = Pilka(stan.pilkaX, stan.pilkaY, stan.vx, stan.vy, 8.f);

    klocki.clear();
    for (const auto& b : stan.bloki)
        klocki.push_back(stworzKlocek(b.typ, b.x, b.y, b.hp));
}

int Gra::wezWynik() const
{
    return wynik;
}