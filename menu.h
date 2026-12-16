#pragma once
#include <SFML/Graphics.hpp>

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
};