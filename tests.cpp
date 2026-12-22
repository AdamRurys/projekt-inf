#include <iostream>
#include "Gra.h"

static int bledy = 0, sprawdzenia = 0;

#define CHECK(cond)                                                       \
    do {                                                                  \
        ++sprawdzenia;                                                    \
        if (!(cond)) {                                                    \
            ++bledy;                                                      \
            std::cerr << "[BLAD] linia " << __LINE__ << ": " #cond "\n";  \
        }                                                                 \
    } while (0)

void testRuchWeza()
{
    Waz w({5, 5}, 3);
    w.ruch();
    CHECK(w.glowa() == Punkt({6, 5}));
    CHECK(w.dlugosc() == 3);
    CHECK(!w.zajmuje({3, 5}));  
    CHECK(w.zajmuje({4, 5}));
}

void testWzrost()
{
    Waz w({5, 5}, 3);
    w.rosnij();
    w.ruch();
    CHECK(w.dlugosc() == 4);
    w.ruch();
    CHECK(w.dlugosc() == 4);    
}

void testZawracanieIgnorowane()
{
    w.ustawKierunek(Kierunek::Lewo);
    w.ruch();
    CHECK(w.glowa() == Punkt({6, 5}));

    w.ustawKierunek(Kierunek::Gora);
    w.ustawKierunek(Kierunek::Lewo);
    w.ruch();
    CHECK(w.glowa() == Punkt({7, 5}) || w.glowa() == Punkt({6, 4}));
    CHECK(!w.uderzylWSiebie());
}

void testUderzenieWSiebie()
{
    Waz w({5, 5}, 5);
    w.ustawKierunek(Kierunek::Dol);   w.ruch();
    w.ustawKierunek(Kierunek::Lewo);  w.ruch();
    CHECK(!w.uderzylWSiebie());
    w.ustawKierunek(Kierunek::Gora);  w.ruch();
    CHECK(w.uderzylWSiebie());
}

void testJedzenieNigdyPodWezem()
{
    std::mt19937 rng(5);
    Waz w({10, 7}, 3);
    Jedzenie j;
    bool ok = true;
    for (int i = 0; i < 500; ++i)
    {
        j.przestaw(Gra::KOLUMNY, Gra::WIERSZE, w, rng);
        const Punkt p = j.pozycja();
        if (w.zajmuje(p) || p.x < 0 || p.x >= Gra::KOLUMNY || p.y < 0 || p.y >= Gra::WIERSZE)
            ok = false;
    }
    CHECK(ok);
}

void testJedzenieGdyBrakMiejsca()
{
    std::mt19937 rng(1);
    Waz w({1, 0}, 2);     
    Jedzenie j;
    CHECK(!j.przestaw(2, 1, w, rng));
}

void testZjedzenieJedzenia()
{
    Gra g(3u);
    g.ustawJedzenie({Gra::KOLUMNY / 2 + 1, Gra::WIERSZE / 2});  
    g.krok();
    CHECK(g.wynik() == 1);
    CHECK(!(g.jedzenie().pozycja() == g.waz().glowa()));      
    g.krok();
    CHECK(g.waz().dlugosc() == 4);
}

void testUderzenieWSciane()
{
    Gra g(3u);
    g.ustawJedzenie({0, 0});
    for (int i = 0; i < 30 && !g.koniec(); ++i)
        g.krok();
    CHECK(g.koniec());
    const int dl = g.waz().dlugosc();
    g.krok();          
    CHECK(g.waz().dlugosc() == dl);
}

void testResetIPrzyspieszanie()
{
    Gra g(3u);
    const float start = g.interwal();
    g.ustawJedzenie({Gra::KOLUMNY / 2 + 1, Gra::WIERSZE / 2});
    g.krok();
    CHECK(g.interwal() < start);         
    g.reset();
    CHECK(g.wynik() == 0 && !g.koniec() && g.waz().dlugosc() == 3);
    CHECK(g.interwal() == start);
}

void testPowtarzalnoscZSeedem()
{
    Gra a(42u), b(42u);
    CHECK(a.jedzenie().pozycja() == b.jedzenie().pozycja());
}

int main()
{
    testRuchWeza();
    testWzrost();
    testZawracanieIgnorowane();
    testUderzenieWSiebie();
    testJedzenieNigdyPodWezem();
    testJedzenieGdyBrakMiejsca();
    testZjedzenieJedzenia();
    testUderzenieWSciane();
    testResetIPrzyspieszanie();
    testPowtarzalnoscZSeedem();

    std::cout << "Sprawdzen: " << sprawdzenia << ", bledow: " << bledy << "\n";
    return bledy == 0 ? 0 : 1;
}
