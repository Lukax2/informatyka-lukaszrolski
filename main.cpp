#include <SFML/Graphics.hpp>
#include "paletka.h"

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);

    paletka p(400.f, 550.f, 100.f, 20.f, 8.f);

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        window.clear();
        p.rysuj(window);
        window.display();
    };
    return 0;
}