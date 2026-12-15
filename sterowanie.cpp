#include <SFML/Window.hpp>
#include "sterowanie.h"

StanWejscia Sterowanie::odczytaj() const
{
    StanWejscia stan;
    stan.lewo = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
                sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left);
    stan.prawo = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
                 sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right);
    return stan;
}