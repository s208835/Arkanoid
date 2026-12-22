#pragma once
#include <SFML/System.hpp>
#include <string>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

struct BlockData {
    float x;
    float y;
    int hp;
};

class GameState {
public:
    void capture(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki);
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    void apply(Paletka& paletka, Pilka& pilka, std::vector<Stone>& bloki) const;

private:
    static constexpr std::size_t MAKS_BLOKOW = 1000;

    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    std::vector<BlockData> blocks;
};
