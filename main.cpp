#include <SFML/Graphics.hpp>
#include <vector>
#include "gra.h"
#include "sterowanie.h"
#include "menu.h"
#include "wyniki.h"

enum class Stan { Menu, Rozgrywka, Wyniki };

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

    Stan stan = Stan::Menu;

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* klawisz = event->getIf<sf::Event::KeyPressed>()) {

                if (stan == Stan::Wyniki) {
                    if (klawisz->code == sf::Keyboard::Key::Escape)
                        stan = Stan::Menu;
                }
                else if (stan == Stan::Menu) {
                    if (klawisz->code == sf::Keyboard::Key::Up)
                        menu.przesunG();
                    if (klawisz->code == sf::Keyboard::Key::Down)
                        menu.przesunD();

                    if (klawisz->code == sf::Keyboard::Key::Enter) {
                        switch (menu.getOpcja()) {
                        case Opcja::NowaGra:
                            gra.reset();
                            stan = Stan::Rozgrywka;
                            break;
                        case Opcja::Wczytaj: {
                            StanGry zapis;
                            if (zapis.loadFromFile("savegame.txt")) {
                                gra.restore(zapis);
                                stan = Stan::Rozgrywka;
                            }
                            break;
                        }
                        case Opcja::Wyniki:
                            tekstListy.setString("Ostatnie wyniki:\n" + wyniki.ostatnieJakoTekst(5) + "\nEsc - powrot");
                            stan = Stan::Wyniki;
                            break;
                        case Opcja::Wyjscie:
                            window.close();
                            break;
                        }
                    }
                }
                else if (stan == Stan::Rozgrywka) {
                    if (klawisz->code == sf::Keyboard::Key::Escape) {
                        gra.capture().saveToFile("savegame.txt");
                        stan = Stan::Menu;
                    }
                }
            }
        }

        if (stan == Stan::Rozgrywka) {
            gra.aktualizuj(sterowanie.odczytaj());

            if (gra.czyKoniec()) {
                wyniki.dopisz(gra.wezWynik());
                stan = Stan::Menu;
            }
        }

        window.clear();
        if (stan == Stan::Menu) {
            menu.draw(window);
        }
        else if (stan == Stan::Rozgrywka) {
            gra.rysuj(window);
            tekstWyniku.setString("Wynik: " + std::to_string(gra.wezWynik()));
            window.draw(tekstWyniku);
        }
        else if (stan == Stan::Wyniki) {
            window.draw(tekstListy);
        }
        window.display();
    }

    return 0;
}