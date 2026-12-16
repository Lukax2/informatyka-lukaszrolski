#include <SFML/Graphics.hpp>
#include <vector>
#include "paletka.h"
#include "pilka.h"
#include "klocek.h"
#include "sterowanie.h"
#include "kolizje.h"
#include "menu.h"

std::vector<Klocek> zbudujKlocki()
{
    std::vector<Klocek> klocki;
    for (int w = 0; w < 7; w++) {
        for (int k = 0; k < 6; k++) {
            int hp = (w < 1) ? 3 : (w < 3) ? 2 : 1;
            klocki.emplace_back(k * 134.f, 50.f + w * 27.f, 130.f, 25.f, hp);
        }
    }
    return klocki;
}

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);

    paletka p(400.f, 550.f, 100.f, 20.f, 8.f);
    Pilka pilka(400.f, 400.f, 4.f, 3.f, 8.f);
    Sterowanie sterowanie;
    Menu menu(800.f, 600.f);

    bool czy_wMenu = true;

    std::vector<Klocek> klocki = zbudujKlocki();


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
                            p = paletka(400.f, 550.f, 100.f, 20.f, 8.f);
                            pilka = Pilka(400.f, 400.f, 4.f, 3.f, 8.f);
                            klocki = zbudujKlocki();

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

                bool wszystkieKlockiRozwalone = true;
                for(const auto& klocek : klocki){
                    if(!klocek.czyZniszczony()){
                        wszystkieKlockiRozwalone = false;
                    }
                }

                if(wszystkieKlockiRozwalone == true){
                    czy_wMenu = true;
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