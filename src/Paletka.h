#pragma once
#include <SFML/Graphics.hpp>
#include <algorithm>

class Paletka {
public:
    Paletka(float x, float y, float szerokosc, float wysokosc) {
        m_ksztalt.setSize({szerokosc, wysokosc});
        m_ksztalt.setFillColor(sf::Color(80, 180, 255));
        m_ksztalt.setPosition({x, y});
    }

    void przesun(float dx) { m_ksztalt.move({dx, 0.f}); }
    void setPosition(sf::Vector2f p) { m_ksztalt.setPosition(p); }

    void ogranicz(float szerokoscPola) {
        sf::Vector2f p = m_ksztalt.getPosition();
        p.x = std::clamp(p.x, 0.f, szerokoscPola - m_ksztalt.getSize().x);
        m_ksztalt.setPosition(p);
    }

    void rysuj(sf::RenderTarget& cel) const { cel.draw(m_ksztalt); }

    sf::Vector2f getPos() const { return m_ksztalt.getPosition(); }
    sf::Vector2f getRozmiar() const { return m_ksztalt.getSize(); }
    sf::FloatRect getBounds() const { return {getPos(), getRozmiar()}; }

private:
    sf::RectangleShape m_ksztalt;
};
