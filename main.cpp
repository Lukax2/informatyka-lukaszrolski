#include <SFML/Graphics.hpp>
#include <vector>
#include "paletka.h"
#include "pilka.h"
#include "klocek.h"
#include "sterowanie.h"
#include "kolizje.h"
#include "menu.h"

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);

    paletka p(400.f, 550.f, 100.f, 20.f, 8.f);
    Pilka pilka(400.f, 400.f, 4.f, 3.f, 8.f);
    Sterowanie sterowanie;
    Menu menu(800.f, 600.f);

    const float SZER_KLOCKA = 130.f;
    const float WYS_KLOCKA = 25.f;
    const float ODSTEP_X = 4.f;
    const float ODSTEP_Y = 2.f;
    const float MARGINES_GORNY = 50.f;

    bool czy_wMenu = true;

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

            if (const auto* klawisz = event->getIf<sf::Event::KeyPressed>()) {
                if (czy_wMenu) {
                    if (klawisz->code == sf::Keyboard::Key::Up)
                        menu.przesunG();
                    if (klawisz->code == sf::Keyboard::Key::Down)
                        menu.przesunD();

                    if (klawisz->code == sf::Keyboard::Key::Enter) {
                        if (menu.getSelectedItem() == 0) {
                            czy_wMenu = false;
                        }

                        if (menu.getSelectedItem() == 3) {
                            window.close();
                        }
                    }
                } else if (klawisz->code == sf::Keyboard::Key::Escape) {
                    czy_wMenu = true;
                }
            }
        }

        StanWejscia wejscie = sterowanie.odczytaj();
            if (!czy_wMenu){
                if (wejscie.lewo)
                    p.ruchLewo();

                if (wejscie.prawo)
                    p.ruchPrawo();

                p.ograniczDoGranic(800.f);

                if (pilka.czySpadla(600.f))
                    czy_wMenu = true;

                pilka.ruch();
                pilka.odbijOdScian(800.f);
                Kolizje::pilkaPaletka(pilka, p);

                for (auto& klocek : klocki) {
                    if (klocek.czyZniszczony())
                        continue;
                    if (Kolizje::pilkaKlocek(pilka, klocek))
                        break;      
                }
            }

        window.clear();
        if (czy_wMenu) {
            menu.draw(window);
        } else {
            p.rysuj(window);
            pilka.rysuj(window);
            for (const auto& klocek : klocki) {
                klocek.rysuj(window);
            }
        }
        window.display();
    }

    return 0;
}