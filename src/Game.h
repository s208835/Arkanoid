#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

class Game {
public:
    static constexpr float SZEROKOSC_POLA = 800.f;
    static constexpr float WYSOKOSC_POLA = 600.f;

    Game();

    void update(sf::Time dt, float kierunek);
    void render(sf::RenderTarget& cel) const;
    void reset();
    void przelaczPauze() { m_pauza = !m_pauza; }

    bool isPaused() const { return m_pauza; }
    bool isFinished() const { return m_koniec; }
    bool isWon() const { return m_wygrana; }

    bool saveGame(const std::string& filename) const;
    bool loadGame(const std::string& filename);

private:
    void zaladujPoziom();
    void krok(float dt, float kierunek);

    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    bool m_pauza = false;
    bool m_koniec = false;
    bool m_wygrana = false;
};