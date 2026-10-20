#include "Game.h"
#include <algorithm>
#include <string>

Game::Game()
    : m_HandPosition(0),
      m_selectedCard(2),
      m_SelectionArea(SelectionArea::Hand),
	  m_SelectedBoardCard(-1),
      m_State(State::MainMenu),
      m_Window(
          sf::VideoMode::getDesktopMode(),
          "Ignite CCG",
          sf::Style::None)
{
    m_Window.setFramerateLimit(60);

    m_CardDatabase.loadFromFile("data/cards.txt");

    m_Battle.getPlayer1().buildTestDeck(m_CardDatabase);
    m_Battle.getPlayer2().buildTestDeck(m_CardDatabase);

    m_CardFont.loadFromFile("fonts/NewYork.ttf");
}

float Game::getScale() const
{
    float scaleX =
        m_Window.getSize().x / REFERENCE_WIDTH;

    float scaleY =
        m_Window.getSize().y / REFERENCE_HEIGHT;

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

// Process user input events
void Game::processEvents()
{
    sf::Event event;

    while (m_Window.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
        {
            m_Window.close();
            continue;
        }

        // Ignore events that are not key presses.
        if (event.type != sf::Event::KeyPressed)
            continue;

        if (event.key.code == sf::Keyboard::Escape)
            m_Window.close();

        if (event.key.code == sf::Keyboard::B)
            m_State = State::Battle;

        if (event.key.code == sf::Keyboard::Space)
            m_Battle.endTurn();

        if (event.key.code == sf::Keyboard::M)
        {
            if (m_SelectionArea != SelectionArea::Hand)
            {
                return;
            }
            else
            {
                playSelectedCard();
            }
        }

            

        if (event.key.code == sf::Keyboard::Right)
            moveSelection(1);

        if (event.key.code == sf::Keyboard::Left)
            moveSelection(-1);
		// Handle up and down arrow keys to switch between hand and board selection
        if (event.key.code == sf::Keyboard::Up)
        {
            int boardCount =
                m_Battle.getPlayer1().getBoard().getCardsOnBoard();

            if (boardCount > 0)
            {
                m_SelectionArea = SelectionArea::Board;

                if (m_SelectedBoardCard < 0 ||
                    m_SelectedBoardCard >= boardCount)
                {
                    m_SelectedBoardCard = boardCount - 1;
                }
            }
        }

        if (event.key.code == sf::Keyboard::Down)
        {
            m_SelectionArea = SelectionArea::Hand;
        }
    }
}

// Play the selected card from the player's hand
void Game::playSelectedCard()
{
    std::vector<Card> &cards =
        m_Battle.getPlayer1().getDeck().getCards();

    if (m_selectedCard < 0 ||
        m_selectedCard >= static_cast<int>(cards.size()))
        return;

    if (!m_Battle.playCard(m_selectedCard))
        return;

    int cardCount = static_cast<int>(cards.size());

    // if there are no cards left in the hand, reset selection and hand position
    if (cardCount == 0)
    {
        m_selectedCard = -1;
        m_HandPosition = 0;
        return;
    }
    if (m_selectedCard >= cardCount)
        m_selectedCard = cardCount - 1;

    m_HandPosition = m_selectedCard - 2;

    /*  if (m_selectedCard >= cardCount)
          m_selectedCard = cardCount - 1;

      int maxHandPosition = std::max(0, cardCount - 5);

      if (m_HandPosition > maxHandPosition)
          m_HandPosition = maxHandPosition;

      if (m_selectedCard < m_HandPosition)
          m_HandPosition = m_selectedCard;

      if (m_selectedCard >= m_HandPosition + 5)
          m_HandPosition = m_selectedCard - 2;
  */
}

// Move the selection left or right in the player's hand
//Revised moveSelection
void Game::moveSelection(int direction)
{
    if (m_SelectionArea == SelectionArea::Hand)
    {
        int cardCount = static_cast<int>(m_Battle.getPlayer1().getDeck().getCards().size());

        if (cardCount == 0)
            return;

        if (direction > 0 && m_selectedCard < cardCount - 1)
            m_selectedCard++;

        if (direction < 0 && m_selectedCard > 0)
            m_selectedCard--;

		m_HandPosition = m_selectedCard - 2;
    }
    else
    {
		int boardCount = m_Battle.getPlayer1().getBoard().getCardsOnBoard();

        if (boardCount == 0)
        {
			m_SelectedBoardCard = -1;
			m_SelectionArea = SelectionArea::Hand;
            return;
        }

        if (direction > 0 && m_SelectedBoardCard < boardCount - 1)
        {
            m_SelectedBoardCard++;
        }

        if (direction < 0 && m_SelectedBoardCard > 0)
        {
            m_SelectedBoardCard--;
		}

        
    }
       
/*
void Game::moveSelection(int direction)
{
    int cardCount = static_cast<int>(
        m_Battle.getPlayer1().getDeck().getCards().size());

    if (cardCount == 0)
        return;

    if (direction > 0 && m_selectedCard < cardCount - 1)
        m_selectedCard++;

    if (direction < 0 && m_selectedCard > 0)
        m_selectedCard--;

    // Adjust the hand position to keep the selected card visible.
    m_HandPosition = m_selectedCard - 2;*/

    /* // old rondell
      if (cardCount <= 5)
            return;

        if (m_selectedCard > m_HandPosition + 2)
            m_HandPosition++;

        if (m_selectedCard < m_HandPosition + 2 &&
            m_HandPosition > 0)
            m_HandPosition--;

        int maxHandPosition = cardCount - 5;

        if (m_HandPosition > maxHandPosition)
            m_HandPosition = maxHandPosition;*/
}

void Game::update()
{
    // Update game logic here.
}

// Render the game state to the window
void Game::drawHand(bool opponentHand)
{
    std::vector<Card> &cards = opponentHand
                                   ? m_Battle.getPlayer2().getDeck().getCards()
                                   : m_Battle.getPlayer1().getDeck().getCards();

    float scale = getScale();
    float width = static_cast<float>(m_Window.getSize().x);
    float height = static_cast<float>(m_Window.getSize().y);
    float centerX = width / 2.0f;

    const float cardWidth = 140.0f * scale;
    const float cardHeight = 190.0f * scale;

    // Outer cards are low, inner cards are higher,
    // and the centre card is fully visible.
    const float xOffsets[] = {
        -240.0f, -120.0f, 0.0f, 120.0f, 240.0f};

    const float bottomOffsets[] = {
        80.0f, 150.0f, 390.0f, 150.0f, 80.0f};

    const float topOffsets[] = {
        0.0f, 40.0f, 200.0f, 40.0f, 0.0f};

    int startIndex = opponentHand ? 0 : m_HandPosition;

    for (int i = 0; i < 5; ++i)
    {
        int cardIndex = startIndex + i;

        if (cardIndex < 0 || cardIndex >= static_cast<int>(cards.size()))
            continue;

        float x =
            centerX + xOffsets[i] * scale - cardWidth / 2.0f;

        float y;

        if (opponentHand)
            y = topOffsets[i] * scale;
        else
            y = height - bottomOffsets[i] * scale;

        sf::RectangleShape cardShape(
            sf::Vector2f(cardWidth, cardHeight));

        cardShape.setPosition(x, y);

        if (opponentHand)
        {
            // Card back: no opponent card information.
            cardShape.setFillColor(sf::Color(45, 45, 70));
            cardShape.setOutlineColor(sf::Color(150, 150, 180));
        }
        else
        {
            cardShape.setFillColor(sf::Color(225, 225, 225));
            cardShape.setOutlineColor(sf::Color::Black);

            if (m_SelectionArea == SelectionArea::Hand && cardIndex == m_selectedCard)
            {
                cardShape.setOutlineColor(sf::Color::Yellow);
				cardShape.setOutlineThickness(5.0f * scale);
			}
        }

        if (opponentHand)
        {
            cardShape.setOutlineThickness(2.0f * scale);
        }

        m_Window.draw(cardShape);

        // Only the player's hand reveals card details.
        if (!opponentHand)
        {
            sf::Text cardText;
            cardText.setFont(m_CardFont);
            cardText.setCharacterSize(
                std::max(
                    12u,
                    static_cast<unsigned int>(18.0f * scale)));
            cardText.setFillColor(sf::Color::Black);

            cardText.setString(
                cards[cardIndex].name + "\n" +
                "Attack: " +
                std::to_string(cards[cardIndex].attack) + "\n" +
                "Defense: " +
                std::to_string(cards[cardIndex].defense) + "\n" +
                "Cost: " +
                std::to_string(cards[cardIndex].cost));

            cardText.setPosition(
                x + 10.0f * scale,
                y + 10.0f * scale);

            m_Window.draw(cardText);
        }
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

        float scale = getScale();
        float height = static_cast<float>(m_Window.getSize().y);

        // Opponent's hand and board.
        drawHand(true);
        m_Battle.getPlayer2().getBoard().draw(
            m_Window, scale, 400.0f * scale);

        // Player's board and hand.
        /*m_Battle.getPlayer1().getBoard().draw(
            m_Window, scale, 550.0f * scale);
        drawHand(false);*/
		//Updated Player's board and hand rendering
		int selectedBoardCard = -1;
        if (m_SelectionArea == SelectionArea::Board)
        {
            selectedBoardCard = m_SelectedBoardCard;
		}
        m_Battle.getPlayer1().getBoard().draw(m_Window, scale, 550.0f * scale, selectedBoardCard);
		drawHand(false);

        // Draw portraits last so they sit in front of nearby cards.
        m_UI.draw(
            m_Window,
            m_Battle.getPlayer1().getLife(),
            m_Battle.getPlayer2().getLife(),
            m_Battle.getPlayer1Mana(),
            m_Battle.getPlayer2Mana(),
            m_Battle.getTurn() == Battle::Turn::Player1,
            scale);
    }

    m_Window.display();
}