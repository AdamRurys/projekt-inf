#pragma once
#include <deque>

struct Punkt
{
    int x = 0;
    int y = 0;

    bool operator==(const Punkt& o) const { return x == o.x && y == o.y; }
};

enum class Kierunek { Gora, Dol, Lewo, Prawo };

inline bool przeciwne(Kierunek a, Kierunek b)
{
    return (a == Kierunek::Gora && b == Kierunek::Dol) || (a == Kierunek::Dol && b == Kierunek::Gora) ||
           (a == Kierunek::Lewo && b == Kierunek::Prawo) || (a == Kierunek::Prawo && b == Kierunek::Lewo);
}

class Waz
{
private:
    std::deque<Punkt> m_segmenty; 
    Kierunek m_kierunek = Kierunek::Prawo;  
    Kierunek m_ostatniRuch = Kierunek::Prawo; 
    int m_doWzrostu = 0;

public:
    explicit Waz(Punkt start, int dlugosc = 3)
    {
        for (int i = 0; i < dlugosc; ++i)
            m_segmenty.push_back({start.x - i, start.y});
    }

    void ustawKierunek(Kierunek k)
    {
        if (!przeciwne(k, m_ostatniRuch))
            m_kierunek = k;
    }

    void ruch()
    {
        Punkt g = m_segmenty.front();
        switch (m_kierunek)
        {
        case Kierunek::Gora:  --g.y; break;
        case Kierunek::Dol:   ++g.y; break;
        case Kierunek::Lewo:  --g.x; break;
        case Kierunek::Prawo: ++g.x; break;
        }
        m_segmenty.push_front(g);
        m_ostatniRuch = m_kierunek;

        if (m_doWzrostu > 0)
            --m_doWzrostu;  
        else
            m_segmenty.pop_back(); 
    }

    void rosnij() { ++m_doWzrostu; }

    bool zajmuje(Punkt p) const
    {
        for (const auto& s : m_segmenty)
            if (s == p) return true;
        return false;
    }

    bool uderzylWSiebie() const
    {
        for (size_t i = 1; i < m_segmenty.size(); ++i)
            if (m_segmenty[i] == m_segmenty.front()) return true;
        return false;
    }

    Punkt glowa() const { return m_segmenty.front(); }
    int dlugosc() const { return static_cast<int>(m_segmenty.size()); }
    const std::deque<Punkt>& segmenty() const { return m_segmenty; }
};
