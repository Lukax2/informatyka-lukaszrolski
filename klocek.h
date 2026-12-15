#include <SFML/Graphics.hpp>

class Klocek{
private:
    float x;
    float y;
    int hp;
    float szerokosc;
    float wysokosc;

    void aktualizujKolor();

public:
    Klocek(float x, float y, float szerokosc, float wysokosc, int hp);

    void trafienie();
    bool czyZniszczony() const;

    void rysuj(sf::RenderTarget& target) const;

    float wezX() const;
    float wezY() const;
    float wezSzerokosc() const;
    float wezWysokosc() const;
    int wezHp() const;

    void a(int a, int b, int c)
};