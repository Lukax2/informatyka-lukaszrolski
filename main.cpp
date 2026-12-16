#include <SFML/Graphics.hpp>
#include <vector>
#include "paletka.h"
#include "pilka.h"
#include "klocek.h"
#include "sterowanie.h"
#include "kolizje.h"

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);

    paletka p(400.f, 550.f, 100.f, 20.f, 8.f);
    Pilka pilka(400.f, 400.f, 4.f, 3.f, 8.f);
    Sterowanie sterowanie;

    const float SZER_KLOCKA = 130.f;
    const float WYS_KLOCKA = 25.f;
    const float ODSTEP_X = 4.f;
    const float ODSTEP_Y = 2.f;
    const float MARGINES_GORNY = 50.f;



    std::vector<Klocek> klocki;
    for (int w = 0; w < 7; w++){
        for (int k = 0; k < 6; k++){
            int hp = (w < 1) ? 3 : (w < 3) ? 2 : 1;
                klocki.emplace_back(k * (SZER_KLOCKA + ODSTEP_X),MARGINES_GORNY + w * (WYS_KLOCKA + ODSTEP_Y), SZER_KLOCKA, WYS_KLOCKA, hp);
        }
    }


    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        StanWejscia wejscie = sterowanie.odczytaj();
        if (wejscie.lewo)
            p.ruchLewo();
        if (wejscie.prawo)
            p.ruchPrawo();
        p.ograniczDoGranic(800.f);

        pilka.ruch();
        pilka.odbijOdScian(800.f);
        Kolizje::pilkaPaletka(pilka, p);

        for (auto& klocek : klocki) {
            if (klocek.czyZniszczony())
                continue;
            if (Kolizje::pilkaKlocek(pilka, klocek))
                break;      
}

        window.clear();
        p.rysuj(window);
        pilka.rysuj(window);
        for (const auto& klocek : klocki){
            klocek.rysuj(window);
        };
        window.display();
    }

    return 0;
}