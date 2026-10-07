#include "Game.h"

Game::Game()
    : m_State(State::MainMenu),

      m_Window(sf::VideoMode(800, 600), "Ignite CCG")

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

        if (event.type == sf::Event::KeyPressed)
        {
            if (event.key.code == sf::Keyboard::B)
                m_State = State::Battle;
            if (event.key.code == sf::Keyboard::Space)
                m_Battle.endTurn();

            if (event.key.code == sf::Keyboard::M)
                m_Battle.spendMana(1);
        }
    }
}

void Game::update()
{
    // Update game logic here
}

void Game::render()
{
    if (m_State == State::MainMenu)
    {
        m_Window.clear(sf::Color(30, 30, 30));
    }
    else if (m_State == State::WorldMap)
    {
        m_Window.clear(sf::Color(30, 30, 80));
    }
    else if (m_State == State::DeckBuilder)
    {
        m_Window.clear(sf::Color(80, 30, 30));
    }
    else if (m_State == State::Battle)
    {
        m_Window.clear(sf::Color(30, 80, 30));

        m_UI.draw(m_Window,
                  m_Battle.getPlayer1().getLife(),
                  m_Battle.getPlayer2().getLife(),
                  m_Battle.getTurn() == Battle::Turn::Player1
                      ? m_Battle.getPlayer1Mana()
                      : m_Battle.getPlayer2Mana(),
                  m_Battle.getTurn() == Battle::Turn::Player1);

        m_Battle.getPlayer1().getBoard().draw(m_Window);
        m_Battle.getPlayer2().getBoard().draw(m_Window);
    }

    m_Window.display();
}