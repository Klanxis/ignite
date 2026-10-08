#include "Game.h"
#include <algorithm>

Game::Game()

    : m_HandPosition(0),
      m_selectedCard(2),

      m_State(State::MainMenu),

      m_Window(sf::VideoMode::getDesktopMode(), "Ignite CCG", sf::Style::None)

{
    m_Window.setFramerateLimit(60);
    m_CardDatabase.loadFromFile("data/cards.txt");
    m_Battle.getPlayer1().buildTestDeck(m_CardDatabase);
    m_CardFont.loadFromFile("graphics/cards/fonts/NewYork.ttf");
}

float Game::getScale() const
{
    float scaleX = m_Window.getSize().x / REFERENCE_WIDTH;
    float scaleY = m_Window.getSize().y / REFERENCE_HEIGHT;
    return std::min(scaleX, scaleY);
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
                if (m_Battle.playCard(m_selectedCard))
                {
                    int cardCount = m_Battle.getPlayer1().getDeck().getCards().size();

                    if (cardCount == 0)
                    {
                        m_selectedCard = -1;
                        m_HandPosition = 0;
                    }
                    else
                    {
                        if (m_selectedCard >= cardCount)
                            m_selectedCard = cardCount - 1;

                        if (m_HandPosition < cardCount - 5)
                        m_HandPosition = std::max(0, cardCount - 5);

                        if (m_selectedCard < m_HandPosition)
                            m_HandPosition = m_selectedCard;
                    }

                }

            if (event.key.code == sf::Keyboard::Escape)
                m_Window.close();

            if (event.key.code == sf::Keyboard::Right)
            {
                if (m_selectedCard < m_Battle.getPlayer1().getDeck().getCards().size() - 1)
                {
                    m_selectedCard++;

                    if (m_selectedCard > m_HandPosition + 2)
                        m_HandPosition++;
                }
            }

            if (event.key.code == sf::Keyboard::Left)
            {
                if (m_selectedCard > 0)
                {
                    m_selectedCard--;

                    if (m_selectedCard < m_HandPosition + 2 && m_HandPosition > 0)
                        m_HandPosition--;
                }
            }
            /* seperate controls
        if (event.key.code == sf::Keyboard::Left)
        {
            if (m_HandPosition > 0)
                m_HandPosition--;
        }
        if (event.key.code == sf::Keyboard::Right)
        {
            if (m_HandPosition < m_Battle.getPlayer1().getDeck().getCards().size() - 5)
                m_HandPosition++;
        }
        if (event.key.code == sf::Keyboard::Left)
        {
            if (m_selectedCard > 0)
                m_selectedCard--;
        }
        if (event.key.code == sf::Keyboard::Right)
        {
            if (m_selectedCard < m_Battle.getPlayer1().getDeck().getCards().size() - 1)
                m_selectedCard++;
        }
                */
        }
    }
}

void Game::update()
{
    // Update game logic here
}
void Game::drawHand()
{
    std::vector<Card> &cards = m_Battle.getPlayer1().getDeck().getCards();
    float scale = getScale();

    const float cardWidth = 140.0f * scale;
    const float cardHeight = 190.0f * scale;
    const float spacing = 10.0f * scale;

    float totalWidth = 5 * cardWidth + 4 * spacing;
    float startX = (m_Window.getSize().x - totalWidth) / 2.0f;
    float startY = m_Window.getSize().y - cardHeight - 20.0f * scale;

    for (int i = 0; i < 5; ++i)
    {
        int cardIndex = m_HandPosition + i;

        if (cardIndex >= cards.size())
            break;

        sf::RectangleShape cardShape(sf::Vector2f(cardWidth, cardHeight));

        cardShape.setPosition(startX + i * (cardWidth + spacing), startY);
        if (cardIndex == m_selectedCard)
        {
            cardShape.setOutlineThickness(5.0f * scale);
            cardShape.setOutlineColor(sf::Color::Yellow);
        }
        sf::Text cardText;
        cardText.setFont(m_CardFont);
        cardText.setCharacterSize(static_cast<unsigned int>(18 * scale));
        cardText.setFillColor(sf::Color::Black);

        cardText.setString(cards[cardIndex].name + "\n" +
                           "Attack: " + std::to_string(cards[cardIndex].attack) + "\n" +
                           "Defense: " + std::to_string(cards[cardIndex].defense) + "\n" +
                           "Cost: " + std::to_string(cards[cardIndex].cost));

        cardText.setPosition(startX + i * (cardWidth + spacing) + 10.f * scale, startY + 10.f * scale);

        m_Window.draw(cardShape);
        m_Window.draw(cardText);
    }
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
        drawHand();
    }

    m_Window.display();
}