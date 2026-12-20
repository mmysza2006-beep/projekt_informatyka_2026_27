#include "GameState.h"
#include <fstream>
#include <iostream>


void GameState::capture(const Paletka& p, const Pilka& b, const std::vector<Stone>& stones)
{
    
    paddlePosition.x = p.getX();
    paddlePosition.y = p.getY();

    
    ballPosition.x = b.getX();
    ballPosition.y = b.getY();
    ballVelocity.x = b.getVx();
    ballVelocity.y = b.getVy();

    
    blocks.clear();
    for (const auto& stone : stones)
    {
        BlockData data;
        data.x = stone.getPosition().x;
        data.y = stone.getPosition().y;
        data.hp = stone.getHP();
        blocks.push_back(data);
    }
}


bool GameState::saveToFile(const std::string& filename)
{
    std::ofstream file(filename);
    if (!file.is_open())
    {
        return false; 
    }

    
    file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";

    
    file << "BALL " << ballPosition.x << " " << ballPosition.y << " "
        << ballVelocity.x << " " << ballVelocity.y << "\n";

    
    file << "BLOCKS_COUNT " << blocks.size() << "\n";

    
    for (const auto& block : blocks)
    {
        file << block.x << " " << block.y << " " << block.hp << "\n";
    }

    file.close();
    return true;
}


bool GameState::loadFromFile(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        return false; 
    }

    std::string label; 

    
    file >> label >> paddlePosition.x >> paddlePosition.y;

   
    file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y;

    
    int blocksCount;
    file >> label >> blocksCount;

    blocks.clear(); 
    for (int i = 0; i < blocksCount; i++)
    {
        float x, y;
        int hp;
        file >> x >> y >> hp;
        blocks.push_back({ x, y, hp });
    }

    file.close();
    return true;
}


void GameState::apply(Paletka& p, Pilka& b, std::vector<Stone>& stones)
{
    p.setPosition(paddlePosition);
    b.reset(ballPosition, ballVelocity);

    
    const float SZEROKOSC = 800.f;
    const int ILOSC_KOLUMN = 6;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (SZEROKOSC - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;
    sf::Vector2f size(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y);

    
    stones.clear();
    for (const auto& data : blocks)
    {
        stones.emplace_back(sf::Vector2f(data.x, data.y), size, data.hp);
    }
}
