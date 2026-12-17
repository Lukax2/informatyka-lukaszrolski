#include <SFML/Graphics.hpp>
#include <vector>
#include "gra.h"
#include "sterowanie.h"
#include "menu.h"
#include "wyniki.h"

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);

    Gra gra;
    Sterowanie sterowanie;
    Menu menu(800.f, 600.f);
    Wyniki wyniki("wyniki.txt");

    sf::Font font;
    if (!font.openFromFile("arial.ttf"))
        return 1;
    sf::Text tekstWyniku(font, "", 20);
    tekstWyniku.setPosition({10.f, 10.f});
    sf::Text tekstListy(font, "", 30);
    tekstListy.setPosition({280.f, 150.f});

    bool czy_wMenu = true;
    bool pokazWyniki = false;


    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* klawisz = event->getIf<sf::Event::KeyPressed>()) {
                if (pokazWyniki) {
                    if (klawisz->code == sf::Keyboard::Key::Escape)
                        pokazWyniki = false;
                } else if (czy_wMenu) {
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
                        if (menu.getSelectedItem() == 2) {
                            std::string lista = "Ostatnie wyniki:\n";
                            std::vector<int> wszystkie = wyniki.wczytaj();

                            int start = 0;
                            if (wszystkie.size() > 5)
                                start = wszystkie.size() - 5;

                            for (int i = start; i < wszystkie.size(); i++) {
                                lista += std::to_string(wszystkie[i]) + "\n";
                            }

                            tekstListy.setString(lista + "\nEsc - powrot");
                            pokazWyniki = true;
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

                if (gra.czyKoniec()) {
                    wyniki.dopisz(gra.wezWynik());
                    czy_wMenu = true;
                }
            }

        window.clear();
        if (pokazWyniki) {
            window.draw(tekstListy);
        } else if (czy_wMenu) {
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