#include <SFML/Graphics.hpp>
#include "gra.h"
#include "sterowanie.h"
#include "menu.h"

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);

    Gra gra;
    Sterowanie sterowanie;
    Menu menu(800.f, 600.f);

    sf::Font font;
    if (!font.openFromFile("arial.ttf"))
        return 1;
    sf::Text tekstWyniku(font, "", 20);
    tekstWyniku.setPosition({10.f, 10.f});

    bool czy_wMenu = true;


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
                            gra.reset();
                            czy_wMenu = false;
                        }
                        if (menu.getSelectedItem() == 1) {
                            StanGry stan;
                            if (stan.loadFromFile("savegame.txt")) {
                                gra.restore(stan);
                                czy_wMenu = false;
                            }
                        }
                        if (menu.getSelectedItem() == 3) {
                            window.close();
                        }
                    }
                } else if (klawisz->code == sf::Keyboard::Key::Escape) {
                    gra.capture().saveToFile("savegame.txt");
                    czy_wMenu = true;
                }
            }
        }

        StanWejscia wejscie = sterowanie.odczytaj();
            if (!czy_wMenu){
                gra.aktualizuj(wejscie);

                if (gra.czyKoniec())
                    czy_wMenu = true;
            }

        window.clear();
        if (czy_wMenu) {
            menu.draw(window);
        } else {
            gra.rysuj(window);
            tekstWyniku.setString("Wynik: " + std::to_string(gra.wezWynik()));
            window.draw(tekstWyniku);
        }
        window.display();
    }

    return 0;
}