#pragma once
#include <algorithm>
#include <random>
#include "Jedzenie.h"
#include "Waz.h"

class Gra
{
public:
    static constexpr int KOLUMNY = 20;
    static constexpr int WIERSZE = 15;

private:
    std::mt19937 m_rng;
    Waz m_waz;
    Jedzenie m_jedzenie;
    int m_wynik = 0;
    bool m_koniec = false;

    static Waz nowyWaz() { return Waz({KOLUMNY / 2, WIERSZE / 2}, 3); }

public:
    explicit Gra(unsigned seed = 1u) : m_rng(seed), m_waz(nowyWaz())
    {
        m_jedzenie.przestaw(KOLUMNY, WIERSZE, m_waz, m_rng);
    }

    void reset()
    {
        m_waz = nowyWaz();
        m_wynik = 0;
        m_koniec = false;
        m_jedzenie.przestaw(KOLUMNY, WIERSZE, m_waz, m_rng);
    }

    void ustawKierunek(Kierunek k) { m_waz.ustawKierunek(k); }
    void krok()
    {
        if (m_koniec)
            return;

        m_waz.ruch();
        const Punkt g = m_waz.glowa();

        const bool poZa = g.x < 0 || g.x >= KOLUMNY || g.y < 0 || g.y >= WIERSZE;
        if (poZa || m_waz.uderzylWSiebie())
        {
            m_koniec = true;
            return;
        }

        if (g == m_jedzenie.pozycja())
        {
            m_waz.rosnij();
            ++m_wynik;
            if (!m_jedzenie.przestaw(KOLUMNY, WIERSZE, m_waz, m_rng))
                m_koniec = true;  
        }
    }

    float interwal() const { return std::max(0.05f, 0.15f - 0.005f * m_wynik); }

    void ustawJedzenie(Punkt p) { m_jedzenie.ustaw(p); } 

    const Waz& waz() const { return m_waz; }
    const Jedzenie& jedzenie() const { return m_jedzenie; }
    int wynik() const { return m_wynik; }
    bool koniec() const { return m_koniec; }
};
