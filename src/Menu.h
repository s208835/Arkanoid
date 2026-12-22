#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

enum class OpcjaMenu { NowaGra, WczytajGre, OstatnieWyniki, Wyjscie };

class Menu {
public:
    Menu(float szerokosc, float wysokosc);
    Menu(const Menu&) = delete;
    Menu& operator=(const Menu&) = delete;

    void przesunG();
    void przesunD();
    OpcjaMenu getSelectedItem() const { return static_cast<OpcjaMenu>(m_wybrany); }

    void draw(sf::RenderTarget& cel) const;
    void drawInfo(sf::RenderTarget& cel, const std::string& tekst) const;

private:
    void wybierz(std::size_t indeks);

    sf::Font m_czcionka;
    std::vector<sf::Text> m_pozycje;
    std::size_t m_wybrany = 0;
    sf::Vector2f m_rozmiar;
};
