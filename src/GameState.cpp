#include "GameState.h"
#include <fstream>
#include <limits>

void GameState::capture(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki) {
    paddlePosition = paletka.getPos();
    ballPosition = pilka.getPos();
    ballVelocity = pilka.getVelocity();

    blocks.clear();
    blocks.reserve(bloki.size());
    for (const Stone& blok : bloki) {
        blocks.push_back({blok.getPosition().x, blok.getPosition().y, blok.getHP()});
    }
}

bool GameState::saveToFile(const std::string& filename) const {
    std::ofstream plik(filename);
    if (!plik) return false;

    plik.precision(std::numeric_limits<float>::max_digits10);
    plik << "PADDLE " << paddlePosition.x << ' ' << paddlePosition.y << '\n';
    plik << "BALL " << ballPosition.x << ' ' << ballPosition.y << ' '
         << ballVelocity.x << ' ' << ballVelocity.y << '\n';
    plik << "BLOCKS_COUNT " << blocks.size() << '\n';
    for (const BlockData& blok : blocks) {
        plik << blok.x << ' ' << blok.y << ' ' << blok.hp << '\n';
    }

    plik.close();
    return !plik.fail();
}

bool GameState::loadFromFile(const std::string& filename) {
    std::ifstream plik(filename);
    if (!plik) return false;

    GameState nowy;
    std::string etykieta;

    if (!(plik >> etykieta >> nowy.paddlePosition.x >> nowy.paddlePosition.y) || etykieta != "PADDLE")
        return false;

    if (!(plik >> etykieta >> nowy.ballPosition.x >> nowy.ballPosition.y
               >> nowy.ballVelocity.x >> nowy.ballVelocity.y) || etykieta != "BALL")
        return false;

    long long liczba = 0;
    if (!(plik >> etykieta >> liczba) || etykieta != "BLOCKS_COUNT") return false;
    if (liczba < 0 || liczba > static_cast<long long>(MAKS_BLOKOW)) return false;

    for (long long i = 0; i < liczba; ++i) {
        BlockData blok{};
        if (!(plik >> blok.x >> blok.y >> blok.hp)) return false;
        if (blok.hp < 0 || blok.hp > Stone::MAKS_HP) return false;
        nowy.blocks.push_back(blok);
    }

    *this = nowy;
    return true;
}

void GameState::apply(Paletka& paletka, Pilka& pilka, std::vector<Stone>& bloki) const {
    paletka.setPosition(paddlePosition);
    pilka.reset(ballPosition, ballVelocity);

    bloki.clear();
    bloki.reserve(blocks.size());
    for (const BlockData& dane : blocks) {
        bloki.emplace_back(sf::Vector2f(dane.x, dane.y), Stone::domyslnyRozmiar(), dane.hp);
    }
}
