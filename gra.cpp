#include "gra.h"
#include "kolizje.h"
#include "specjalnyKlocek.h"
#include "stale.h"

Gra::Gra()
    : p(PALETKA_X, PALETKA_Y, PALETKA_SZEROKOSC, PALETKA_WYSOKOSC, PALETKA_SZYBKOSC),
      pilka(PILKA_X, PILKA_Y, PILKA_VX, PILKA_VY, PILKA_PROMIEN)
{
    zbudujKlocki();
}

void Gra::reset()
{
    p = paletka(PALETKA_X, PALETKA_Y, PALETKA_SZEROKOSC, PALETKA_WYSOKOSC, PALETKA_SZYBKOSC);
    pilka = Pilka(PILKA_X, PILKA_Y, PILKA_VX, PILKA_VY, PILKA_PROMIEN);
    zbudujKlocki();
    wynik = 0;
}

void Gra::zbudujKlocki()
{
    klocki.clear();
    for (int w = 0; w < LICZBA_RZEDOW; w++) {
        for (int k = 0; k < LICZBA_KOLUMN; k++) {
            int hp = (w < 1) ? 3 : (w < 3) ? 2 : 1;
            int typ = (w == 0 && k % 2 == 0) ? 1 : 0;
            float x = k * (KLOCEK_SZEROKOSC + ODSTEP_X);
            float y = MARGINES_GORNY + w * (KLOCEK_WYSOKOSC + ODSTEP_Y);
            klocki.push_back(stworzKlocek(typ, x, y, hp));
        }
    }
}

void Gra::aktualizuj(const StanWejscia& wejscie)
{
    if (wejscie.lewo)
        p.ruchLewo();
    if (wejscie.prawo)
        p.ruchPrawo();
    p.ograniczDoGranic(SZEROKOSC_OKNA);

    pilka.ruch();
    pilka.odbijOdScian(SZEROKOSC_OKNA);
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
        return std::make_unique<KlocekZloty>(x, y, KLOCEK_SZEROKOSC, KLOCEK_WYSOKOSC, hp);
    return std::make_unique<Klocek>(x, y, KLOCEK_SZEROKOSC, KLOCEK_WYSOKOSC, hp);
}

bool Gra::czyKoniec() const
{
    return pilka.czySpadla(WYSOKOSC_OKNA) || klocki.empty();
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
    p = paletka(stan.paletkaX, PALETKA_Y, PALETKA_SZEROKOSC, PALETKA_WYSOKOSC, PALETKA_SZYBKOSC);
    pilka = Pilka(stan.pilkaX, stan.pilkaY, stan.vx, stan.vy, PILKA_PROMIEN);

    klocki.clear();
    for (const auto& b : stan.bloki)
        klocki.push_back(stworzKlocek(b.typ, b.x, b.y, b.hp));
}

int Gra::wezWynik() const
{
    return wynik;
}