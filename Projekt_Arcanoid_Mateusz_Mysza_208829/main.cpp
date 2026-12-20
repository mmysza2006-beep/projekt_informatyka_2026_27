#include <SFML/Graphics.hpp>
#include <iostream>
#include "Menu.h"
#include "Game.h"
#include "GameState.h"


enum class Stan { Menu, Playing, Exiting };

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(window.getSize().x, window.getSize().y);
    Game game; 
    Stan currentState = Stan::Menu;

    sf::Clock zegar;

    while (window.isOpen())
    {
        
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (currentState == Stan::Menu)
                {
                    
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up)
                    {
                        menu.moveUp();
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Down)
                    {
                        menu.moveDown();
                    }

                    
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 0)
                    {
                        currentState = Stan::Playing;
                    }

                    
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 1)
                    {
                        GameState zapis;
                        if (zapis.loadFromFile("zapis.txt"))
                        {
                            zapis.apply(game.getPaletka(), game.getPilka(), game.getBloki());
                            std::cout << "Gra wczytana!\n";
                            currentState = Stan::Playing;
                        }
                        else
                        {
                            std::cout << "Blad: nie ma pliku zapis.txt\n";
                        }
                    }

                    
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 2)
                    {
                        currentState = Stan::Exiting;
                    }
                }
                else if (currentState == Stan::Playing)
                {
                   
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = Stan::Menu;
                    }

                    
                    if (keyPressed->scancode == sf::Keyboard::Scancode::F5)
                    {
                        GameState zapis;
                        zapis.capture(game.getPaletka(), game.getPilka(), game.getBloki());
                        if (zapis.saveToFile("zapis.txt"))
                        {
                            std::cout << "Gra zapisana!\n";
                        }
                        else
                        {
                            std::cout << "Blad zapisu!\n";
                        }
                    }
                }
            }
        }

        if (currentState == Stan::Exiting)
        {
            window.close();
        }

        
        sf::Time dt = zegar.restart();
        if (currentState == Stan::Playing)
        {
            game.update(dt);

            if (game.czyKoniecGry())
            {
                std::cout << "MISS! KONIEC GRY\n";
                game = Game();               
                currentState = Stan::Menu;   
            }
        }

        
        window.clear();
        if (currentState == Stan::Menu)
        {
            menu.draw(window);
        }
        else if (currentState == Stan::Playing)
        {
            game.render(window);
        }
        window.display();
    }

    return 0;
}
