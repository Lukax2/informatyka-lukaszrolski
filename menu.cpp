#include "menu.h"
#include <iostream>

Menu::Menu(float width, float height)
{
    wybrana = 0;

    if (!font.openFromFile("arial.ttf")) {
        std::cout << "Brak czcionki arial.ttf\n";
    }
}

void Menu::przesunG()
{
    wybrana--;
    if (wybrana < 0) {
        wybrana = 3;
    }
}

void Menu::przesunD()
{
    wybrana++;
    if (wybrana > 3) {
        wybrana = 0;
    }
}

int Menu::getSelectedItem() const
{
    return wybrana;
}

void Menu::draw(sf::RenderTarget& target) const
{
    const char* napisy[4] = {"Nowa gra", "Wczytaj gre", "Ostatnie wyniki", "Wyjscie"};

    for (int i = 0; i < 4; i++) {
        sf::Text tekst(font, napisy[i]);
        tekst.setPosition({270.f, 150.f + i * 80.f});

        if (i == wybrana) {
            tekst.setFillColor(sf::Color::Green);
        } else {
            tekst.setFillColor(sf::Color::White);
        }

        target.draw(tekst);
    }
}

Opcja Menu::getOpcja() const
{
    return static_cast<Opcja>(getSelectedItem());
}