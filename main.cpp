#include <SFML/Graphics.hpp>
#include <optional>
#include <string>
#include "Gra.h"

constexpr int ROZMIAR = 32;  

void rysuj(sf::RenderTarget& cel, const Gra& gra)
{
    sf::RectangleShape pole({ROZMIAR - 2.f, ROZMIAR - 2.f});

    // jedzenie
    const Punkt j = gra.jedzenie().pozycja();
    pole.setPosition({j.x * ROZMIAR + 1.f, j.y * ROZMIAR + 1.f});
    pole.setFillColor(sf::Color(230, 60, 60));
    cel.draw(pole);

    // waz
    const auto& seg = gra.waz().segmenty();
    for (size_t i = 0; i < seg.size(); ++i)
    {
        sf::Color kolor = (i == 0) ? sf::Color(140, 255, 140) : sf::Color(40, 190, 60);
        if (gra.koniec())
            kolor = (i == 0) ? sf::Color(200, 200, 200) : sf::Color(120, 120, 120);
        pole.setPosition({seg[i].x * ROZMIAR + 1.f, seg[i].y * ROZMIAR + 1.f});
        pole.setFillColor(kolor);
        cel.draw(pole);
    }
}

int main()
{
    sf::RenderWindow okno(sf::VideoMode({Gra::KOLUMNY * ROZMIAR, Gra::WIERSZE * ROZMIAR}), "Waz");
    okno.setFramerateLimit(60);

    Gra gra(std::random_device{}());
    sf::Clock zegar;
    float akumulator = 0.f;

    while (okno.isOpen())
    {
        while (const std::optional zdarzenie = okno.pollEvent())
        {
            if (zdarzenie->is<sf::Event::Closed>())
            {
                okno.close();
            }
            else if (const auto* klawisz = zdarzenie->getIf<sf::Event::KeyPressed>())
            {
                using Sc = sf::Keyboard::Scancode;
                switch (klawisz->scancode)
                {
                case Sc::Up:    case Sc::W: gra.ustawKierunek(Kierunek::Gora);  break;
                case Sc::Down:  case Sc::S: gra.ustawKierunek(Kierunek::Dol);   break;
                case Sc::Left:  case Sc::A: gra.ustawKierunek(Kierunek::Lewo);  break;
                case Sc::Right: case Sc::D: gra.ustawKierunek(Kierunek::Prawo); break;
                case Sc::Enter: if (gra.koniec()) gra.reset(); break;
                case Sc::Escape: okno.close(); break;
                default: break;
                }
            }
        }

        akumulator += std::min(zegar.restart().asSeconds(), 0.25f);
        while (akumulator >= gra.interwal())
        {
            akumulator -= gra.interwal();
            gra.krok();
        }

        std::string tytul = "Waz  -  wynik: " + std::to_string(gra.wynik());
        if (gra.koniec())
            tytul += "  -  KONIEC, Enter = od nowa";
        okno.setTitle(tytul);

        okno.clear(sf::Color(20, 20, 30));
        rysuj(okno, gra);
        okno.display();
    }
    return 0;
}
