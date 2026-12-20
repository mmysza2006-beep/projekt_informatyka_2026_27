
#pragma once
#include <SFML/Graphics.hpp>
#include <string>

#define MAX_LICZBA_POZIOMOW 3   

class Menu
{
private:
    sf::Font m_font;
    std::string m_napisy[MAX_LICZBA_POZIOMOW] = { "Nowa gra", "Wczytaj gre", "Wyjscie" };
    int m_wybrany;
    float m_szerokosc;
    float m_wysokosc;

public:
    Menu(float szerokosc, float wysokosc)
        : m_wybrany(0), m_szerokosc(szerokosc), m_wysokosc(wysokosc)
    {
        if (!m_font.openFromFile("C:/Windows/Fonts/arial.ttf"))
        {
           
        }
    }

    void moveUp()
    {
        if (m_wybrany > 0)
            m_wybrany--;
    }

    void moveDown()
    {
        if (m_wybrany < MAX_LICZBA_POZIOMOW - 1)
            m_wybrany++;
    }

    int getSelectedItem() const
    {
        return m_wybrany;
    }

    void draw(sf::RenderWindow& window)
    {
        for (int i = 0; i < MAX_LICZBA_POZIOMOW; i++)
        {
            sf::Text tekst(m_font, m_napisy[i], 40);
            if (i == m_wybrany)
                tekst.setFillColor(sf::Color::Green);
            else
                tekst.setFillColor(sf::Color::White);
            tekst.setPosition({ m_szerokosc / 2.f - 100.f, m_wysokosc / (MAX_LICZBA_POZIOMOW + 1) * (i + 1) });
            window.draw(tekst);
        }
    }
};