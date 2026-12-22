#pragma once
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <array>

class Stone {
public:
    static constexpr int MAKS_HP = 3;

    static sf::Vector2f domyslnyRozmiar() { return {104.f, 36.f}; }

    Stone(sf::Vector2f pozycja, sf::Vector2f rozmiar, int hp)
        : m_punktyZycia(std::clamp(hp, 0, MAKS_HP)) {
        m_ksztalt.setPosition(pozycja);
        m_ksztalt.setSize(rozmiar);
        m_ksztalt.setOutlineThickness(-2.f);
        m_ksztalt.setOutlineColor(sf::Color::White);
        aktualizujKolor();
    }

    void trafienie() {
        if (isDestroyed()) return;
        --m_punktyZycia;
        aktualizujKolor();
    }

    void draw(sf::RenderTarget& cel) const {
        if (!isDestroyed()) cel.draw(m_ksztalt);
    }

    bool isDestroyed() const { return m_punktyZycia <= 0; }
    int getHP() const { return m_punktyZycia; }
    sf::Vector2f getPosition() const { return m_ksztalt.getPosition(); }
    sf::FloatRect getBounds() const { return {m_ksztalt.getPosition(), m_ksztalt.getSize()}; }

private:
    void aktualizujKolor() {
        static const std::array<sf::Color, MAKS_HP + 1> kolory = {
            sf::Color::Transparent, sf::Color::Red, sf::Color::Yellow, sf::Color::Blue};
        m_ksztalt.setFillColor(kolory[static_cast<std::size_t>(m_punktyZycia)]);
    }

    sf::RectangleShape m_ksztalt;
    int m_punktyZycia;
};