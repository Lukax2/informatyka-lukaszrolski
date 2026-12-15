#include <SFML/Graphics.hpp>
#include "paletka.h"
#include "pilka.h"
#include "sterowanie.h"
#include "kolizje.h"

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);

    paletka p(400.f, 550.f, 100.f, 20.f, 8.f);
    Pilka pilka(400.f, 400.f, 4.f, 3.f, 8.f);
    Sterowanie sterowanie;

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

        window.clear();
        p.rysuj(window);
        pilka.rysuj(window);
        window.display();
    }

    return 0;
}