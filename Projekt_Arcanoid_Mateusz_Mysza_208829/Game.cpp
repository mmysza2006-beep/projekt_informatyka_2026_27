#include "Game.h"
#include <iostream>
#include <algorithm> 

const float WIDTH = 800.f;
const float HEIGHT = 600.f;


Game::Game()
    : m_paletka(400.f, 550.f, 100.f, 20.f, 8.f),
    m_pilka(400.f, 400.f, 4.f, 3.f, 8.f),
    m_koniecGry(false),
    m_klatka(0)
{
    
    const float SZEROKOSC = WIDTH;
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (SZEROKOSC - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    m_bloki.reserve(ILOSC_KOLUMN * ILOSC_WIERSZY);

    for (int y = 0; y < ILOSC_WIERSZY; y++)
    {
        for (int x = 0; x < ILOSC_KOLUMN; x++)
        {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;

            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            sf::Vector2f pos(posX, posY);
            sf::Vector2f size(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y);
            m_bloki.emplace_back(pos, size, L);
        }
    }
}


void Game::update(sf::Time dt)
{
    
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
    {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
    {
        m_paletka.moveRight();
    }
    m_paletka.clampToBounds(WIDTH);

    
    m_pilka.move();
    m_pilka.collideWalls(WIDTH, HEIGHT);
    if (m_pilka.collidePaddle(m_paletka))
    {
        std::cout << "HIT PADDLE\n";
    }

    for (auto& stone : m_bloki)
    {
        if (stone.isDestroyed() == false)
        {
            float pilkaX = m_pilka.getX();
            float pilkaY = m_pilka.getY();
            float r = m_pilka.getRadius();

            float blokLewo = stone.getPosition().x;
            float blokPrawo = stone.getPosition().x + stone.getSize().x;
            float blokGora = stone.getPosition().y;
            float blokDol = stone.getPosition().y + stone.getSize().y;

            if (pilkaX + r > blokLewo && pilkaX - r < blokPrawo &&
                pilkaY + r > blokGora && pilkaY - r < blokDol)
            {
                stone.trafienie();
                m_pilka.bounceY();
                std::cout << "HIT BLOCK\n";
                break;
            }
        }
    }

   
    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(),
            [](const Stone& s) { return s.isDestroyed(); }),
        m_bloki.end()
    );

   
    if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT)
    {
        m_koniecGry = true;
    }

    
    m_klatka++;
    if (m_klatka % 10 == 0)
    {
        std::cout << "x=" << m_pilka.getX() << " y=" << m_pilka.getY()
            << " vx=" << m_pilka.getVx() << " vy=" << m_pilka.getVy() << std::endl;
    }
}


void Game::render(sf::RenderTarget& target)
{
    for (auto& stone : m_bloki)
    {
        stone.draw(target);
    }
    m_paletka.draw(target);
    m_pilka.draw(target);
}

bool Game::czyKoniecGry() const
{
    return m_koniecGry;
}


Paletka& Game::getPaletka()
{
    return m_paletka;
}

Pilka& Game::getPilka()
{
    return m_pilka;
}

std::vector<Stone>& Game::getBloki()
{
    return m_bloki;
}
