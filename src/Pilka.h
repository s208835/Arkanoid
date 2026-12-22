#pragma once
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include "Paletka.h"
#include "Stone.h"

class Pilka {
public:
    Pilka(float x, float y, float promien) {
        m_ksztalt.setRadius(promien);
        m_ksztalt.setFillColor(sf::Color::White);
        m_ksztalt.setPosition({x, y});
    }

    void aktualizuj(float dt, sf::Vector2f pole) {
        m_ksztalt.move(m_predkosc * dt);

        const float d = 2.f * getPromien();
        sf::Vector2f p = getPos();

        if (p.x < 0.f) {
            p.x = 0.f;
            m_predkosc.x = std::abs(m_predkosc.x);
        } else if (p.x + d > pole.x) {
            p.x = pole.x - d;
            m_predkosc.x = -std::abs(m_predkosc.x);
        }
        if (p.y < 0.f) {
            p.y = 0.f;
            m_predkosc.y = std::abs(m_predkosc.y);
        }
        m_ksztalt.setPosition(p);
    }

    bool odbijOdPaletki(const Paletka& paletka) {
        if (m_predkosc.y <= 0.f) return false;
        if (!getBounds().findIntersection(paletka.getBounds())) return false;

        const float polowa = paletka.getRozmiar().x / 2.f;
        const float srodekPaletki = paletka.getPos().x + polowa;
        const float trafienie = std::clamp((getPos().x + getPromien() - srodekPaletki) / polowa, -1.f, 1.f);
        const float szybkosc = std::hypot(m_predkosc.x, m_predkosc.y);

        m_predkosc.x = szybkosc * trafienie * 0.8f;
        m_predkosc.y = -std::sqrt(szybkosc * szybkosc - m_predkosc.x * m_predkosc.x);
        m_ksztalt.setPosition({getPos().x, paletka.getPos().y - 2.f * getPromien()});
        return true;
    }

    bool odbijOdBloku(const Stone& blok) {
        if (blok.isDestroyed()) return false;
        const sf::FloatRect pilka = getBounds();
        const sf::FloatRect cel = blok.getBounds();
        const auto czescWspolna = pilka.findIntersection(cel);
        if (!czescWspolna) return false;

        if (czescWspolna->size.x < czescWspolna->size.y) {
            const bool zLewej = pilka.getCenter().x < cel.getCenter().x;
            m_predkosc.x = zLewej ? -std::abs(m_predkosc.x) : std::abs(m_predkosc.x);
        } else {
            const bool zGory = pilka.getCenter().y < cel.getCenter().y;
            m_predkosc.y = zGory ? -std::abs(m_predkosc.y) : std::abs(m_predkosc.y);
        }
        return true;
    }

    void rysuj(sf::RenderTarget& cel) const { cel.draw(m_ksztalt); }

    void reset(sf::Vector2f pozycja, sf::Vector2f predkosc) {
        m_ksztalt.setPosition(pozycja);
        m_predkosc = predkosc;
    }

    sf::Vector2f getPos() const { return m_ksztalt.getPosition(); }
    sf::Vector2f getVelocity() const { return m_predkosc; }
    float getPromien() const { return m_ksztalt.getRadius(); }
    sf::FloatRect getBounds() const { return {getPos(), {2.f * getPromien(), 2.f * getPromien()}}; }

private:
    sf::CircleShape m_ksztalt;
    sf::Vector2f m_predkosc{240.f, -180.f};
};
