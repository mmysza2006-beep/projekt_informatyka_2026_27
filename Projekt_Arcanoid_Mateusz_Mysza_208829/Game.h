#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"


class Game
{
private:
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    bool m_koniecGry;            
    int m_klatka;                

public:
    Game();                                
    void update(sf::Time dt);              
    void render(sf::RenderTarget& target); 
    bool czyKoniecGry() const;             

    Paletka& getPaletka();
    Pilka& getPilka();
    std::vector<Stone>& getBloki();
};
