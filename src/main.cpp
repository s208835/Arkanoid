#include <SFML/Graphics.hpp>
#include <cstdio>
#include <exception>
#include <iostream>
#include <optional>
#include <string>
#include <vector>
#include "Game.h"
#include "Menu.h"

enum class AppState { Menu, Playing, Scores };

namespace {
const std::string PLIK_ZAPISU = "zapis.txt";
constexpr std::size_t WIDOCZNE_WYNIKI = 10;

std::string opisWynikow(const std::vector<std::string>& wyniki, std::size_t przewiniecie) {
    std::string tekst = "Ostatnie gry:\n\n";
    if (wyniki.empty()) tekst += "Brak rozegranych gier\n";
    for (std::size_t i = przewiniecie; i < wyniki.size() && i < przewiniecie + WIDOCZNE_WYNIKI; ++i) {
        tekst += wyniki[wyniki.size() - 1 - i] + '\n';
    }
    return tekst + "\n(góra/dół - przewijanie, ESC - powrót)";
}

float odczytajKierunek() {
    float kierunek = 0.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Left)) kierunek -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Right)) kierunek += 1.f;
    return kierunek;
}
}

int main() {
    try {
        const sf::Vector2u rozmiar(static_cast<unsigned>(Game::SZEROKOSC_POLA),
                                   static_cast<unsigned>(Game::WYSOKOSC_POLA));
        sf::RenderWindow okno(sf::VideoMode(rozmiar), "Arkanoid", sf::Style::Titlebar | sf::Style::Close);
        okno.setFramerateLimit(60);

        Menu menu(Game::SZEROKOSC_POLA, Game::WYSOKOSC_POLA);
        Game gra;
        AppState stan = AppState::Menu;
        std::vector<std::string> wyniki;
        std::size_t przewiniecie = 0;
        sf::Clock zegar;

        while (okno.isOpen()) {
            while (const std::optional zdarzenie = okno.pollEvent()) {
                if (zdarzenie->is<sf::Event::Closed>()) okno.close();

                const auto* klawisz = zdarzenie->getIf<sf::Event::KeyPressed>();
                if (!klawisz) continue;
                const auto kod = klawisz->scancode;

                if (stan == AppState::Menu) {
                    if (kod == sf::Keyboard::Scancode::Up) {
                        menu.przesunG();
                    } else if (kod == sf::Keyboard::Scancode::Down) {
                        menu.przesunD();
                    } else if (kod == sf::Keyboard::Scancode::Enter) {
                        switch (menu.getSelectedItem()) {
                        case OpcjaMenu::NowaGra:
                            gra.reset();
                            stan = AppState::Playing;
                            break;
                        case OpcjaMenu::WczytajGre:
                            if (gra.loadGame(PLIK_ZAPISU)) {
                                std::cout << "Gra wczytana!\n";
                                stan = AppState::Playing;
                            } else {
                                std::cout << "Nie mozna wczytac gry (brak pliku lub zly format).\n";
                            }
                            break;
                        case OpcjaMenu::OstatnieWyniki:
                            przewiniecie = 0;
                            stan = AppState::Scores;
                            break;
                        case OpcjaMenu::Wyjscie:
                            okno.close();
                            break;
                        }
                    }
                } else if (kod == sf::Keyboard::Scancode::Escape) {
                    stan = AppState::Menu;
                } else if (stan == AppState::Playing) {
                    if (kod == sf::Keyboard::Scancode::P) {
                        gra.przelaczPauze();
                    } else if (kod == sf::Keyboard::Scancode::S) {
                        std::cout << (gra.saveGame(PLIK_ZAPISU) ? "Gra zapisana!\n" : "Blad zapisu gry!\n");
                    }
                } else if (kod == sf::Keyboard::Scancode::Up && przewiniecie > 0) {
                    --przewiniecie;
                } else if (kod == sf::Keyboard::Scancode::Down && przewiniecie + WIDOCZNE_WYNIKI < wyniki.size()) {
                    ++przewiniecie;
                }
            }

            if (!okno.isOpen()) break;

            const sf::Time dt = zegar.restart();
            if (stan == AppState::Playing) {
                gra.update(dt, okno.hasFocus() ? odczytajKierunek() : 0.f);
                if (gra.isFinished()) {
                    wyniki.push_back(gra.isWon() ? "Wygrana" : "Przegrana");
                    if (!gra.isWon()) std::remove(PLIK_ZAPISU.c_str());
                    stan = AppState::Menu;
                }
            }

            okno.clear();
            if (stan == AppState::Menu) {
                menu.draw(okno);
            } else if (stan == AppState::Playing) {
                gra.render(okno);
                if (gra.isPaused()) menu.drawInfo(okno, "PAUZA");
            } else {
                menu.drawInfo(okno, opisWynikow(wyniki, przewiniecie));
            }
            okno.display();
        }
    } catch (const std::exception& blad) {
        std::cerr << blad.what() << '\n';
        return 1;
    }
    return 0;
}