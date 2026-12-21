#pragma once
#include <SFML/Graphics.hpp>
enum class Opcja { NowaGra, Wczytaj, Wyniki, Wyjscie };

class Menu {
private:
    sf::Font font;
    int wybrana;

public:
    Menu(float width, float height);
    
    void przesunG();
    void przesunD();
    int getSelectedItem() const;
    void draw(sf::RenderTarget& target) const;

    Opcja getOpcja() const;
};