#pragma once
#include <random>
#include <vector>
#include "Waz.h"

class Jedzenie
{
private:
    Punkt m_pozycja{0, 0};

public:
    Punkt pozycja() const { return m_pozycja; }
    void ustaw(Punkt p) { m_pozycja = p; }
    bool przestaw(int kolumny, int wiersze, const Waz& waz, std::mt19937& rng)
    {
        std::vector<Punkt> wolne;
        for (int y = 0; y < wiersze; ++y)
            for (int x = 0; x < kolumny; ++x)
                if (!waz.zajmuje({x, y}))
                    wolne.push_back({x, y});

        if (wolne.empty())
            return false;

        m_pozycja = wolne[rng() % wolne.size()];
        return true;
    }
};
