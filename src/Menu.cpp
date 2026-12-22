#include "Menu.h"
#include <array>
#include <filesystem>
#include <stdexcept>

namespace {
sf::String zUtf8(const std::string& tekst) {
    return sf::String::fromUtf8(tekst.begin(), tekst.end());
}

void wysrodkuj(sf::Text& tekst, float x, float y) {
    const sf::FloatRect obszar = tekst.getLocalBounds();
    tekst.setOrigin(obszar.getCenter());
    tekst.setPosition({x, y});
}
}

Menu::Menu(float szerokosc, float wysokosc) : m_rozmiar(szerokosc, wysokosc) {
    const std::array<const char*, 3> sciezki = {
        "arial.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"};

    bool wczytana = false;
    for (const char* sciezka : sciezki) {
        if (std::filesystem::exists(sciezka) && m_czcionka.openFromFile(sciezka)) {
            wczytana = true;
            break;
        }
    }
    if (!wczytana) {
        throw std::runtime_error("Nie mozna wczytac czcionki. Skopiuj arial.ttf do katalogu programu.");
    }

    const std::array<const char*, 4> nazwy = {"Nowa gra", "Wczytaj grę", "Ostatnie wyniki", "Wyjście"};
    for (std::size_t i = 0; i < nazwy.size(); ++i) {
        sf::Text pozycja(m_czcionka, zUtf8(nazwy[i]), 36);
        wysrodkuj(pozycja, szerokosc / 2.f, wysokosc / (nazwy.size() + 1) * (i + 1));
        m_pozycje.push_back(pozycja);
    }
    wybierz(0);
}

void Menu::wybierz(std::size_t indeks) {
    m_pozycje[m_wybrany].setFillColor(sf::Color::White);
    m_pozycje[m_wybrany].setStyle(sf::Text::Regular);
    m_wybrany = indeks;
    m_pozycje[m_wybrany].setFillColor(sf::Color::Cyan);
    m_pozycje[m_wybrany].setStyle(sf::Text::Bold);
}

void Menu::przesunG() {
    wybierz((m_wybrany + m_pozycje.size() - 1) % m_pozycje.size());
}

void Menu::przesunD() {
    wybierz((m_wybrany + 1) % m_pozycje.size());
}

void Menu::draw(sf::RenderTarget& cel) const {
    for (const sf::Text& pozycja : m_pozycje) cel.draw(pozycja);
}

void Menu::drawInfo(sf::RenderTarget& cel, const std::string& tekst) const {
    sf::Text opis(m_czcionka, zUtf8(tekst), 28);
    wysrodkuj(opis, m_rozmiar.x / 2.f, m_rozmiar.y / 2.f);
    cel.draw(opis);
}
