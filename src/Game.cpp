#include "Game.h"
#include "GameState.h"
#include <algorithm>

namespace {
constexpr float SZEROKOSC_PALETKI = 120.f;
constexpr float WYSOKOSC_PALETKI = 16.f;
constexpr float PREDKOSC_PALETKI = 500.f;
constexpr float PROMIEN_PILKI = 8.f;
constexpr float MAKS_DT = 0.05f;
constexpr float MAKS_KROK = 1.f / 240.f;
}

Game::Game()
    : m_paletka(0.f, 0.f, SZEROKOSC_PALETKI, WYSOKOSC_PALETKI),
      m_pilka(0.f, 0.f, PROMIEN_PILKI) {
    reset();
}

void Game::reset() {
    m_paletka.setPosition({(SZEROKOSC_POLA - SZEROKOSC_PALETKI) / 2.f, WYSOKOSC_POLA - 40.f});
    m_pilka.reset({SZEROKOSC_POLA / 2.f - PROMIEN_PILKI, WYSOKOSC_POLA - 70.f}, {240.f, -240.f});
    zaladujPoziom();
    m_pauza = false;
    m_koniec = false;
    m_wygrana = false;
}

void Game::zaladujPoziom() {
    constexpr int KOLUMNY = 7;
    constexpr int WIERSZE = 4;
    constexpr float ODSTEP = 6.f;

    const sf::Vector2f rozmiar = Stone::domyslnyRozmiar();
    const float lewy = (SZEROKOSC_POLA - KOLUMNY * rozmiar.x - (KOLUMNY - 1) * ODSTEP) / 2.f;

    m_bloki.clear();
    for (int w = 0; w < WIERSZE; ++w) {
        const int hp = w == 0 ? 3 : (w == 1 ? 2 : 1);
        for (int k = 0; k < KOLUMNY; ++k) {
            const sf::Vector2f pozycja(lewy + k * (rozmiar.x + ODSTEP), 50.f + w * (rozmiar.y + ODSTEP));
            m_bloki.emplace_back(pozycja, rozmiar, hp);
        }
    }
}

void Game::update(sf::Time dt, float kierunek) {
    float pozostalo = std::min(dt.asSeconds(), MAKS_DT);
    while (pozostalo > 0.f && !m_koniec && !m_pauza) {
        const float czas = std::min(pozostalo, MAKS_KROK);
        krok(czas, kierunek);
        pozostalo -= czas;
    }
}

void Game::krok(float dt, float kierunek) {
    m_paletka.przesun(kierunek * PREDKOSC_PALETKI * dt);
    m_paletka.ogranicz(SZEROKOSC_POLA);

    m_pilka.aktualizuj(dt, {SZEROKOSC_POLA, WYSOKOSC_POLA});
    m_pilka.odbijOdPaletki(m_paletka);

    for (Stone& blok : m_bloki) {
        if (m_pilka.odbijOdBloku(blok)) {
            blok.trafienie();
            break;
        }
    }

    const bool wszystkieZbite = std::all_of(m_bloki.begin(), m_bloki.end(),
                                            [](const Stone& b) { return b.isDestroyed(); });
    if (wszystkieZbite) {
        m_koniec = true;
        m_wygrana = true;
    } else if (m_pilka.getPos().y > WYSOKOSC_POLA) {
        m_koniec = true;
    }
}

void Game::render(sf::RenderTarget& cel) const {
    for (const Stone& blok : m_bloki) blok.draw(cel);
    m_paletka.rysuj(cel);
    m_pilka.rysuj(cel);
}

bool Game::saveGame(const std::string& filename) const {
    GameState stan;
    stan.capture(m_paletka, m_pilka, m_bloki);
    return stan.saveToFile(filename);
}

bool Game::loadGame(const std::string& filename) {
    GameState stan;
    if (!stan.loadFromFile(filename)) return false;
    stan.apply(m_paletka, m_pilka, m_bloki);
    m_pauza = false;
    m_koniec = false;
    m_wygrana = false;
    return true;
}