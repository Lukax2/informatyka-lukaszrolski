#include "menu.h"
#include "stale.h"
#include <iostream>

Menu::Menu(float width, float height)
{
    wybrana = 0;

    if (!font.openFromFile(PLIK_CZCIONKI)) {
        std::cout << "Brak czcionki\n";
    }
}

void Menu::przesunG()
{
    wybrana--;
    if (wybrana < 0) {
        wybrana = LICZBA_OPCJI - 1;
    }
}

void Menu::przesunD()
{
    wybrana++;
    if (wybrana >= LICZBA_OPCJI) {
        wybrana = 0;
    }
}

int Menu::getSelectedItem() const
{
    return wybrana;
}

void Menu::draw(sf::RenderTarget& target) const
{
    const char* napisy[LICZBA_OPCJI] = {"Nowa gra", "Wczytaj gre", "Ostatnie wyniki", "Wyjscie"};

    for (int i = 0; i < LICZBA_OPCJI; i++) {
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