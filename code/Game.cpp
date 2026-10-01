#include "Game.h"


Game::Game()
: m_Window(sf::VideoMode(800, 600), "Ignite CCG")
{
       m_Window.setFramerateLimit(60);
}

void Game::run()
{
    while (m_Window.isOpen())
    {
        processEvents();
        update();
        render();
    }
}

void Game::processEvents()
{
    sf::Event event;
    while (m_Window.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
            m_Window.close();
    }
}

void Game::update()
{
    // Update game logic here
}

void Game::render()
{
    m_Window.clear(sf::Color(30, 30, 30)); // Clear the window with a dark color    
    // Render game objects here
    m_Window.display();
}