#include "Game.h"
#include <algorithm>
#include <string> 
#include <fstream> // File reading and writing

Game::Game()
    : m_HandPosition(0),
      m_selectedCard(2),
      m_SelectionArea(SelectionArea::Hand),
      m_SelectedBoardCard(-1),
      m_CombatState(CombatState::Passive),
      m_AttackingCard(-1),
      m_State(State::MainMenu),
      m_TargetCard(-1),
      m_TargetPlayer(false),
      m_InspectingCard(false),
      m_Window(
          sf::VideoMode::getDesktopMode(),
          "Ignite CCG",
          sf::Style::None)
{
    m_Window.setFramerateLimit(60);

    m_CardDatabase.loadFromFile("data/cards.txt");

    // Load the player's saved level progress
    std::ifstream progressFile("level_progress.txt");

    if (progressFile.is_open())
    {
        int savedLevel;

        // Read and validate the saved level
        if (progressFile >> savedLevel)
        {
            if (savedLevel >= 1 && savedLevel <= 3)
            {
                m_UnlockedLevel = savedLevel;
            }
        }

        progressFile.close();
    }

    // Load the previously saved custom deck
    std::ifstream file("saved_deck.txt");

    if (file.is_open())
    {
        int index;

        // Read and validate each saved card index
        while (file >> index)
        {
            if (index >= 0 &&
                index < m_CardDatabase.getCardCount() &&
                m_SavedDeck.size() < 30)
            {
                m_SavedDeck.push_back(index);
            }
        }

        file.close();

        // Restore the deck if it contains 30 cards
        if (m_SavedDeck.size() == 30)
        {
            m_CustomDeck = m_SavedDeck;
            m_DeckMessage = "Saved deck loaded!";
        }
        else
        {
            // Discard incomplete saved decks from memory
            m_SavedDeck.clear();
        }
    }

    m_Battle.getPlayer1().buildTestDeck(m_CardDatabase);
    m_Battle.getPlayer2().buildTestDeck(m_CardDatabase);

    m_CardFont.loadFromFile("fonts/NewYork.ttf");
}

// Reset the battle state to its initial configuration
void Game::resetBattle()
{
    m_Battle = Battle();
    m_AI = AI();

    // Use the saved custom deck if it is complete
    if (m_SavedDeck.size() == 30)
    {
        // Add each selected card to the player's deck
        for (int index : m_SavedDeck)
        {
            m_Battle.getPlayer1().getDeck().addCard(
                m_CardDatabase.getCard(index)
            );
        }
    }
    else
    {
        // Use the default deck if no custom deck is saved
        m_Battle.getPlayer1().buildTestDeck(m_CardDatabase);
    }

    m_Battle.getPlayer2().buildTestDeck(m_CardDatabase);

    m_HandPosition = 0;
    m_selectedCard = 2;
    m_SelectionArea = SelectionArea::Hand;
    m_SelectedBoardCard = -1;

    m_CombatState = CombatState::Passive;
    m_AttackingCard = -1;
    m_TargetCard = -1;
    m_TargetPlayer = false;

    m_InspectingCard = false;
    m_ShowSurrenderMenu = false;
    m_SelectedSurrenderOption = 0;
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

        if (event.type != sf::Event::KeyPressed)
        {
            continue;
        }
		// Handle Escape key for various states
        if (event.key.code == sf::Keyboard::Escape) 
        {
            if (m_State == State::Battle)
            {
                m_ShowSurrenderMenu = !m_ShowSurrenderMenu;
                m_SelectedSurrenderOption = 0;
            }
            else if (m_State == State::DeckBuilder ||
                m_State == State::HowToPlay ||
                m_State == State::WorldMap)
            {
                m_State = State::MainMenu;
            }
            else if (m_State == State::MainMenu)
            {
                m_Window.close();
            }

            continue;
        }

		// Menu navigation
        if (m_State == State::MainMenu)
        {
            if (event.key.code == sf::Keyboard::Down ||
                event.key.code == sf::Keyboard::S)
            {
                m_SelectedMenuOption++;

                if (m_SelectedMenuOption > 3)
                    m_SelectedMenuOption = 0;
            }

            if (event.key.code == sf::Keyboard::Up ||
                event.key.code == sf::Keyboard::W)
            {
                m_SelectedMenuOption--;

                if (m_SelectedMenuOption < 0)
                    m_SelectedMenuOption = 3;
            }
        }

		// Handle menu selection
        if (m_State == State::MainMenu &&
            event.key.code == sf::Keyboard::Enter)
        {
            switch (m_SelectedMenuOption)
            {
            case 0:
                // Open the level selection screen
                m_SelectedLevel = 0;
                m_State = State::WorldMap;
                break;

            case 1:
                // Deck Builder
                m_State = State::DeckBuilder;
                break;
         
            case 2:
				m_State = State::HowToPlay; // How to Play
                break;

            case 3:
                m_Window.close();
                break;
            }

            continue;
        }

		// Handle surrender menu navigation and selection
        if (m_State == State::Battle && m_ShowSurrenderMenu)
        {
            if (event.key.code == sf::Keyboard::W ||
                event.key.code == sf::Keyboard::Up ||
                event.key.code == sf::Keyboard::S ||
                event.key.code == sf::Keyboard::Down)
            {
                m_SelectedSurrenderOption = 1 - m_SelectedSurrenderOption;
            }

            if (event.key.code == sf::Keyboard::E ||
                event.key.code == sf::Keyboard::Enter ||
                event.key.code == sf::Keyboard::M)
            {
                if (m_SelectedSurrenderOption == 1)
                {
                    m_State = State::MainMenu;
                }

                m_ShowSurrenderMenu = false;
            }

            continue;
        }

        // Handle deck builder controls
        if (m_State == State::DeckBuilder)
        {
            int count = m_CardDatabase.getCardCount();

            if (count == 0)
                continue;

            // Move between cards
            if (event.key.code == sf::Keyboard::D)
                m_SelectedDeckCard++;

            if (event.key.code == sf::Keyboard::A)
                m_SelectedDeckCard--;

            if (event.key.code == sf::Keyboard::W)
                m_SelectedDeckCard -= 5;

            if (event.key.code == sf::Keyboard::S)
                m_SelectedDeckCard += 5;

            // Keep selection within the collection
            m_SelectedDeckCard = std::max(
                0, std::min(m_SelectedDeckCard, count - 1)
            );

            // Add the selected card using E
            if (event.key.code == sf::Keyboard::E)
            {
                // Limit the deck to 30 unique cards
                if (m_CustomDeck.size() < 30 &&
                    std::find(m_CustomDeck.begin(),
                        m_CustomDeck.end(),
                        m_SelectedDeckCard) == m_CustomDeck.end())
                {
                    m_CustomDeck.push_back(m_SelectedDeckCard);
                }
            }

            // Remove the selected card using X
            if (event.key.code == sf::Keyboard::X)
            {
                auto it = std::find(m_CustomDeck.begin(),
                    m_CustomDeck.end(),
                    m_SelectedDeckCard);

                if (it != m_CustomDeck.end())
                {
                    m_CustomDeck.erase(it);
                }
            }

            // Save the deck using Enter
            if (event.key.code == sf::Keyboard::Enter)
            {
                // A complete deck must contain 30 cards
                if (m_CustomDeck.size() == 30)
                {
                    m_SavedDeck = m_CustomDeck;

                    // Save the selected card indices to a file
                    std::ofstream file("saved_deck.txt");

                    if (file.is_open())
                    {
                        // Write each card index on a separate line
                        for (int index : m_SavedDeck)
                        {
                            file << index << "\n";
                        }

                        file.close();

                        // Confirm that the deck was saved
                        m_DeckMessage = "Deck saved!";
                    }
                    else
                    {
                        // Display an error if the save file could not be opened
                        m_DeckMessage = "Failed to save deck!";
                    }                   
                }
                else
                {
                    m_DeckMessage = "30 cards required!";
                }
            }

            // Scroll when selection leaves the visible grid
            int row = m_SelectedDeckCard / 5;

            if (row < m_DeckScrollRow)
                m_DeckScrollRow = row;

            if (row >= m_DeckScrollRow + 3)
                m_DeckScrollRow = row - 2;

            continue;
        }

        // Handle level selection controls
        if (m_State == State::WorldMap)
        {
            // Move between levels using A and D
            if (event.key.code == sf::Keyboard::A)
                m_SelectedLevel--;

            if (event.key.code == sf::Keyboard::D)
                m_SelectedLevel++;

            // Keep the selection within the three levels
            m_SelectedLevel = std::max(
                0, std::min(m_SelectedLevel, 2)
            );

            // Start the selected level using Enter
            if (event.key.code == sf::Keyboard::Enter)
            {
                // Prevent access to locked levels
                if (m_SelectedLevel + 1 <= m_UnlockedLevel)
                {
                    // Reset the battle before starting
                    resetBattle();

                    // Set the AI difficulty based on the selected level
                    for (int i = 0; i < m_SelectedLevel; i++)
                    {
                        m_AI.nextDifficulty();
                    }

                    // Enter the battle screen
                    m_State = State::Battle;
                }
            }

            continue;
        }

		// Debug: switch to battle state
        if (event.key.code == sf::Keyboard::B)
        {
            m_State = State::Battle;
            continue;
        }

        if (m_State != State::Battle)
        {
            continue;
        }

        // Debug: switch AI difficulty
        if (event.key.code == sf::Keyboard::F3)
        {
            m_AI.nextDifficulty();
            continue;
        }

        // Toggle the card inspection panel
        if (event.key.code == sf::Keyboard::I)
        {
            if (m_InspectingCard)
            {
                m_InspectingCard = false;
            }
            else if (getSelectedCard() != nullptr)
            {
                m_InspectingCard = true;
            }

            continue;
        }

        // Disable other controls while inspecting a card
        if (m_InspectingCard)
        {
            continue;
        }      

        // Handle controls after victory or defeat
        if (m_Battle.isGameOver())
        {
            // Return to level selection
            if (event.key.code == sf::Keyboard::Enter)
            {
                m_State = State::WorldMap;
            }

            continue;
        }

        // End turn and cancel any active attack
        if (event.key.code == sf::Keyboard::Space)
        {
            m_CombatState = CombatState::Passive;
            m_AttackingCard = -1;
            m_TargetPlayer = false;
            m_TargetCard = 0;

            m_Battle.endTurn();
            continue;
        }

        // Currently only Player 1 has keyboard controls
        if (m_Battle.getTurn() != Battle::Turn::Player1)
        {
            continue;
        }
        // Cancel the current attack
        if (event.key.code == sf::Keyboard::X)
        {
            if (m_CombatState == CombatState::Attacking)
            {
                m_CombatState = CombatState::Passive;
                m_AttackingCard = -1;
                m_TargetCard = -1;
                m_TargetPlayer = false;
            }

            continue;
        }
        // Universal action key
        if (event.key.code == sf::Keyboard::M ||
            event.key.code == sf::Keyboard::E ||
            event.key.code == sf::Keyboard::Enter)
        {
            if (m_CombatState == CombatState::Attacking)
            {
                confirmAttack();
            }
            else if (m_SelectionArea == SelectionArea::Hand)
            {
                playSelectedCard();
            }
            else
            {
                startAttack();
            }

            continue;
        }

        if (event.key.code == sf::Keyboard::Right ||
            event.key.code == sf::Keyboard::D)
        {
            moveSelection(1);
            continue;
        }

        if (event.key.code == sf::Keyboard::Left ||
            event.key.code == sf::Keyboard::A)
        {
            moveSelection(-1);
            continue;
        }

        if (event.key.code == sf::Keyboard::Up ||
            event.key.code == sf::Keyboard::W)
        {
            if (m_CombatState == CombatState::Attacking)
            {
                // Target the opposing player directly
                m_TargetPlayer = true;
                m_TargetCard = -1;
            }
            else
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

            continue;
        }
        // Return to the hand or target the enemy board
        if (event.key.code == sf::Keyboard::Down ||
            event.key.code == sf::Keyboard::S)
        {
            if (m_CombatState == CombatState::Attacking)
            {
                // Target the enemy's board
                int enemyCardCount =
                    m_Battle.getPlayer2().getBoard().getCardsOnBoard();

                if (enemyCardCount > 0)
                {
                    m_TargetPlayer = false;
                    m_TargetCard = 0;
                }
            }
            else
            {
                m_SelectionArea = SelectionArea::Hand;
            }

            continue;
        }
    }
}

// Play the selected card from the player's hand
void Game::playSelectedCard()
{
    // Only allow playing cards from the hand during Player 1's turn and if the game is not over
    if (m_SelectionArea != SelectionArea::Hand ||
        m_Battle.getTurn() != Battle::Turn::Player1 ||
        m_Battle.isGameOver())
    {
        return;
    }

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

void Game::startAttack()
{
    if (m_SelectionArea != SelectionArea::Board)
    {
        return;
    }

    Card *card = m_Battle.getPlayer1().getBoard().getCard(m_SelectedBoardCard);

    if (card == nullptr)
    {
        return;
    }

    // A card can only attack once per turn
    if (card->hasAttacked)
    {
        return;
    }

    // Prevent entering Attack Mode without enough mana
    if (card->cost > m_Battle.getPlayer1Mana())
    {
        return;
    }

    m_AttackingCard = m_SelectedBoardCard;
    m_CombatState = CombatState::Attacking;

    // Select the first enemy card, or the enemy player
    int enemyCardCount = m_Battle.getPlayer2().getBoard().getCardsOnBoard();

    if (enemyCardCount > 0)
    {
        m_TargetPlayer = false;
        m_TargetCard = 0;
    }
    else
    {
        m_TargetPlayer = true;
        m_TargetCard = -1;
    }
}

void Game::confirmAttack()
{
    if (m_CombatState != CombatState::Attacking)
    {
        return;
    }

    bool attackSuccessful = false;

    if (m_TargetPlayer)
    {
        // Direct attack against opposing player
        attackSuccessful = m_Battle.attackPlayer(m_AttackingCard);
    }
    else
    {
        // Attack the selected enemy card
        attackSuccessful = m_Battle.attackCard(m_AttackingCard, m_TargetCard);
    }

    if (!attackSuccessful)
    {
        return;
    }

    // Return to normal selection
    m_CombatState = CombatState::Passive;
    m_AttackingCard = -1;
    m_TargetCard = 0;
    m_TargetPlayer = false;
}

// Move the selection left or right in the player's hand
// Revised moveSelection
void Game::moveSelection(int direction)
{
    // Attack Mode: move between enemy cards
    if (m_CombatState == CombatState::Attacking)
    {
        int enemyCardCount =
            m_Battle.getPlayer2().getBoard().getCardsOnBoard();

        if (enemyCardCount == 0)
        {
            m_TargetPlayer = true;
            m_TargetCard = -1;
            return;
        }

        if (m_TargetPlayer)
        {
            m_TargetPlayer = false;
            m_TargetCard = 0;
            return;
        }

        if (direction > 0 && m_TargetCard < enemyCardCount - 1)
        {
            m_TargetCard++;
        }

        if (direction < 0 && m_TargetCard > 0)
        {
            m_TargetCard--;
        }

        return;
    }

    // Normal hand selection
    if (m_SelectionArea == SelectionArea::Hand)
    {
        int cardCount = static_cast<int>(
            m_Battle.getPlayer1().getDeck().getCards().size());

        if (cardCount == 0)
        {
            return;
        }

        if (direction > 0 && m_selectedCard < cardCount - 1)
        {
            m_selectedCard++;
        }

        if (direction < 0 && m_selectedCard > 0)
        {
            m_selectedCard--;
        }

        m_HandPosition = m_selectedCard - 2;
    }
    // Normal board selection
    else
    {
        int boardCount =
            m_Battle.getPlayer1().getBoard().getCardsOnBoard();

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
}

// Get the currently selected card based on the selection area
Card *Game::getSelectedCard()
{
    // Inspect an enemy card during Attack Mode
    if (m_CombatState == CombatState::Attacking)
    {
        if (m_TargetPlayer)
        {
            return nullptr;
        }

        return m_Battle.getPlayer2().getBoard().getCard(m_TargetCard);
    }

    // Inspect a card in the player's hand
    if (m_SelectionArea == SelectionArea::Hand)
    {
        std::vector<Card> &cards =
            m_Battle.getPlayer1().getDeck().getCards();

        if (m_selectedCard < 0 ||
            m_selectedCard >= static_cast<int>(cards.size()))
        {
            return nullptr;
        }

        return &cards[m_selectedCard];
    }

    // Inspect a card on the player's board
    if (m_SelectionArea == SelectionArea::Board)
    {
        return m_Battle.getPlayer1().getBoard().getCard(m_SelectedBoardCard);
    }

    return nullptr;
}

void Game::update()
{
    if (m_ShowSurrenderMenu)
    {
        return;
    }

    if (m_State != State::Battle)
    {
        return;
    }

    if (m_Battle.isGameOver())
    {
        // Unlock the next level if the player wins
        if (m_Battle.getPlayer2().getLife() <= 0)
        {
            // Only unlock the next available level
            if (m_SelectedLevel + 1 == m_UnlockedLevel &&
                m_UnlockedLevel < 3)
            {
                m_UnlockedLevel++;

                // Save the player's unlocked level progress
                std::ofstream progressFile("level_progress.txt");

                if (progressFile.is_open())
                {
                    // Write the highest unlocked level
                    progressFile << m_UnlockedLevel;
                    progressFile.close();
                }
            }
        }

        return;
    }

    // Let the AI play during Player 2's turn
    if (m_Battle.getTurn() == Battle::Turn::Player2)
    {
        m_AI.takeTurn(m_Battle);
        

        // Return card selection to the player's hand
        m_SelectionArea = SelectionArea::Hand;
        m_HandPosition = 0;

        int cardCount = static_cast<int>(
            m_Battle.getPlayer1().getDeck().getCards().size());

        if (cardCount > 0)
        {
            m_selectedCard = std::min(2, cardCount - 1);
        }
        else
        {
            m_selectedCard = -1;
        }

        m_SelectedBoardCard = -1;
        m_CombatState = CombatState::Passive;
        m_AttackingCard = -1;
        m_TargetCard = 0;
        m_TargetPlayer = false;
    }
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

    const float cardWidth = 150.0f * scale;
    const float cardHeight = 210.0f * scale;

    // Outer cards are low, inner cards are higher,
    // and the centre card is fully visible.
    const float xOffsets[] = {
    -330.0f, -165.0f, 0.0f, 165.0f, 330.0f
    };

    const float bottomOffsets[] = {
    245.0f, 260.0f, 275.0f, 260.0f, 245.0f
    };

    const float topOffsets[] = {
        45.0f, 55.0f, 65.0f, 55.0f, 45.0f
    };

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

		// Draw the card face or back depending on whose hand it is
        if (!opponentHand)
        {
            cards[cardIndex].draw(m_Window, x, y, cardWidth, cardHeight);
        }
        else
        {
            static sf::Texture backTexture;
            static bool backLoaded =
                backTexture.loadFromFile("assets/card_back.png");

            if (backLoaded)
            {
                sf::Sprite backSprite(backTexture);

                backSprite.setPosition(x, y);

                backSprite.setScale(
                    cardWidth / backTexture.getSize().x,
                    cardHeight / backTexture.getSize().y
                );

                m_Window.draw(backSprite);
            }
        }

       
    }
}

// Draw the card inspection panel for the currently selected card
void Game::drawCardInspection()
{
    Card *card = getSelectedCard();

    if (card == nullptr)
    {
        return;
    }

    float scale = getScale();

    float windowWidth =
        static_cast<float>(m_Window.getSize().x);

    float windowHeight =
        static_cast<float>(m_Window.getSize().y);

    // Darken the background while inspecting
    sf::RectangleShape background(
        sf::Vector2f(windowWidth, windowHeight));

    background.setFillColor(sf::Color(0, 0, 0, 180));
    m_Window.draw(background);

    // Large card preview dimensions
    float cardWidth = 420.0f * scale;
    float cardHeight = 600.0f * scale;

    float x = (windowWidth - cardWidth) / 2.0f;
    float y = (windowHeight - cardHeight) / 2.0f;

    // Draw the inspection card
    sf::RectangleShape cardShape(
        sf::Vector2f(cardWidth, cardHeight));

    cardShape.setPosition(x, y);
    cardShape.setFillColor(sf::Color(100, 100, 110));
    cardShape.setOutlineColor(sf::Color(200, 160, 60));
    cardShape.setOutlineThickness(5.0f * scale);

    m_Window.draw(cardShape);
    card->draw(m_Window, x, y, cardWidth, cardHeight);
}

void Game::render()
{
    if (m_State == State::MainMenu)
    {
        m_Window.clear(sf::Color(30, 30, 30));

        static sf::Texture menuTexture;
        static bool menuLoaded =
            menuTexture.loadFromFile("assets/Menu.png");

        if (menuLoaded)
        {
            sf::Sprite menuBackground(menuTexture);

            menuBackground.setScale(
                static_cast<float>(m_Window.getSize().x) /
                menuTexture.getSize().x,

                static_cast<float>(m_Window.getSize().y) /
                menuTexture.getSize().y
            );

            m_Window.draw(menuBackground);

            static sf::Texture buttonTexture;
            static bool buttonLoaded =
                buttonTexture.loadFromFile("assets/menu_button.png");

            float width = static_cast<float>(m_Window.getSize().x);
            float height = static_cast<float>(m_Window.getSize().y);

            if (buttonLoaded)
            {
                for (int i = 0; i < 4; i++)
                {
                    sf::Sprite button(buttonTexture);

                    button.setScale(
                        width / buttonTexture.getSize().x,
                        height / buttonTexture.getSize().y
                    );

                    button.setPosition(0, height * 0.123f * i);

                    if (i == m_SelectedMenuOption)
                    {
                        button.setColor(sf::Color(255, 210, 130));
                    }
                    else
                    {
                        button.setColor(sf::Color(180, 180, 180));
                    }

                    m_Window.draw(button);

                    const std::string menuOptions[] = {
                            "PLAY",
                            "DECK BUILDER",
                            "HOW TO PLAY",
                            "EXIT"
                    };

                    sf::Text buttonText;
                    buttonText.setFont(m_CardFont);
                    buttonText.setString(menuOptions[i]);
                    buttonText.setCharacterSize(38 * getScale());
                    buttonText.setStyle(sf::Text::Bold);
                    buttonText.setFillColor(sf::Color(255, 235, 205));

                    sf::FloatRect bounds = buttonText.getLocalBounds();

                    buttonText.setOrigin(
                        bounds.left + bounds.width / 2,
                        bounds.top + bounds.height / 2
                    );

                    buttonText.setPosition(
                        width * 0.5f,
                        height * (0.509f + 0.123f * i)
                    );

                    m_Window.draw(buttonText);
                }
            }
        }
    }
    else if (m_State == State::WorldMap)
    {
        m_Window.clear(sf::Color(30, 30, 80));

        // Load the level selection background
        static sf::Texture levelTexture;
        static bool levelLoaded =
            levelTexture.loadFromFile("assets/level_background.png");

        // Draw the background to fit the window
        if (levelLoaded)
        {
            sf::Sprite background(levelTexture);

            background.setScale(
                float(m_Window.getSize().x) / levelTexture.getSize().x,
                float(m_Window.getSize().y) / levelTexture.getSize().y
            );

            m_Window.draw(background);

            // Load the level panel texture
            static sf::Texture panelTexture;
            static bool panelLoaded =
                panelTexture.loadFromFile("assets/level_panel.png");

            float levelWidth = m_Window.getSize().x;
            float levelHeight = m_Window.getSize().y;

            // Draw the three level panels
            if (panelLoaded)
            {
                for (int i = 0; i < 3; i++)
                {
                    sf::Sprite panel(panelTexture);

                    // Scale the panel to the screen resolution
                    panel.setScale(
                        levelWidth / panelTexture.getSize().x,
                        levelHeight / panelTexture.getSize().y
                    );

                    // Space the panels evenly across the screen
                    panel.setPosition(levelWidth * 0.30f * i, 0);

                    // Darken panels that have not been unlocked
                    if (i + 1 > m_UnlockedLevel)
                    {
                        panel.setColor(sf::Color(100, 100, 100));
                    }

                    m_Window.draw(panel);

                    // Highlight the currently selected level
                    if (i == m_SelectedLevel)
                    {
                        sf::RectangleShape highlight(
                            sf::Vector2f(levelWidth * 0.226f,
                                levelHeight * 0.54f)
                        );

                        highlight.setPosition(
                            levelWidth * (0.083f + i * 0.30f),
                            levelHeight * 0.224f
                        );

                        highlight.setFillColor(sf::Color::Transparent);
                        highlight.setOutlineColor(sf::Color(255, 215, 100));
                        highlight.setOutlineThickness(4.0f * getScale());

                        m_Window.draw(highlight);
                    }
                }
            }

            // Helper function for drawing level selection text
            auto drawLevelText = [&](std::string label, float x, float y, int size)
                {
                    sf::Text text;
                    text.setFont(m_CardFont);
                    text.setString(label);
                    text.setCharacterSize(size * getScale());
                    text.setStyle(sf::Text::Bold);
                    text.setFillColor(sf::Color(255, 235, 205));

                    // Centre the text around its position
                    sf::FloatRect bounds = text.getLocalBounds();

                    text.setOrigin(
                        bounds.left + bounds.width / 2,
                        bounds.top + bounds.height / 2
                    );

                    text.setPosition(levelWidth * x, levelHeight * y);
                    m_Window.draw(text);
                };

            // Display level names
            drawLevelText("LEVEL 1", 0.194f, 0.30f, 40);
            drawLevelText("LEVEL 2", 0.494f, 0.30f, 40);
            drawLevelText("LEVEL 3", 0.794f, 0.30f, 40);

            // Display difficulty labels below the shields
            drawLevelText("EASY", 0.194f, 0.66f, 42);
            drawLevelText("MEDIUM", 0.494f, 0.66f, 42);
            drawLevelText("HARD", 0.794f, 0.66f, 42);

            // Display the level selection heading
            drawLevelText("SELECT LEVEL", 0.5f, 0.12f, 60);

            // Load the level selection back button
            static sf::Texture levelBackTexture;
            static bool levelBackLoaded =
                levelBackTexture.loadFromFile("assets/level_back_button.png");

            // Draw the back button
            if (levelBackLoaded)
            {
                sf::Sprite backButton(levelBackTexture);

                // Scale the button to the screen resolution
                backButton.setScale(
                    levelWidth / levelBackTexture.getSize().x,
                    levelHeight / levelBackTexture.getSize().y
                );

                m_Window.draw(backButton);
            }

            // Display the back button text
            drawLevelText("ESC - BACK", 0.187f, 0.898f, 34);

            // Load the locked level icon
            static sf::Texture lockTexture;
            static bool lockLoaded =
                lockTexture.loadFromFile("assets/level_lock.png");

            // Display lock icons on locked levels
            if (lockLoaded)
            {
                for (int i = 0; i < 3; i++)
                {
                    // Only draw locks on levels not yet unlocked
                    if (i + 1 > m_UnlockedLevel)
                    {
                        sf::Sprite lock(lockTexture);

                        // Scale the lock texture to the screen
                        lock.setScale(
                            levelWidth / lockTexture.getSize().x,
                            levelHeight / lockTexture.getSize().y
                        );

                        // Position the lock on the corresponding panel
                        lock.setPosition(
                            levelWidth * 0.30f * i,
                            -levelHeight * 0.18f
                        );

                        m_Window.draw(lock);
                    }
                }
            }

        }

    }
    else if (m_State == State::DeckBuilder)
    {
        m_Window.clear(sf::Color(45, 30, 20));

		// Draw the deck builder background image
        static sf::Texture deckTexture;
        static bool deckLoaded =
            deckTexture.loadFromFile("assets/deck_background.png");

        if (deckLoaded)
        {
            sf::Sprite background(deckTexture);

            background.setScale(
                float(m_Window.getSize().x) / deckTexture.getSize().x,
                float(m_Window.getSize().y) / deckTexture.getSize().y
            );

            m_Window.draw(background);
        }

        sf::Text title;
        title.setFont(m_CardFont);
        title.setString("DECK BUILDER");
        title.setCharacterSize(50 * getScale());
        title.setStyle(sf::Text::Bold);
        title.setFillColor(sf::Color(255, 235, 205));

        sf::FloatRect bounds = title.getLocalBounds();

        title.setOrigin(
            bounds.left + bounds.width / 2,
            bounds.top + bounds.height / 2
        );

        title.setPosition(
            m_Window.getSize().x * 0.5f,
            m_Window.getSize().y * 0.10f
        );

        m_Window.draw(title);

		// Draw the save and back buttons
        static sf::Texture saveTexture;
        static sf::Texture backTexture;

        static bool saveLoaded =
            saveTexture.loadFromFile("assets/deck_save_button.png");

        static bool backLoaded =
            backTexture.loadFromFile("assets/deck_back_button.png");

        float width = m_Window.getSize().x;
        float height = m_Window.getSize().y;

		if (saveLoaded) // Draw the save button
        {
            sf::Sprite saveButton(saveTexture);
            saveButton.setScale(
                width / saveTexture.getSize().x,
                height / saveTexture.getSize().y
            );
            m_Window.draw(saveButton);
        }

        if (backLoaded) // Draw the back button
        {
            sf::Sprite backButton(backTexture);
            backButton.setScale(
                width / backTexture.getSize().x,
                height / backTexture.getSize().y
            );
            m_Window.draw(backButton);
        }

       //deck builder text
        auto drawDeckText = [&](std::string label, float x, float y, int size)
            {
                sf::Text text;
                text.setFont(m_CardFont);
                text.setString(label);
                text.setCharacterSize(size * getScale());
                text.setStyle(sf::Text::Bold);
                text.setFillColor(sf::Color(255, 235, 205));

                sf::FloatRect bounds = text.getLocalBounds();

                text.setOrigin(
                    bounds.left + bounds.width / 2,
                    bounds.top + bounds.height / 2
                );

                text.setPosition(width * x, height * y);
                m_Window.draw(text);
            };

        drawDeckText("CARD COLLECTION", 0.35f, 0.19f, 36);
        drawDeckText("YOUR DECK", 0.82f, 0.19f, 36);
        // Display the current number of selected cards
        drawDeckText(
            std::to_string(m_CustomDeck.size()) + " / 30 CARDS",
            0.82f, 0.25f, 30
        );

        // Display the names of the selected cards
        for (int i = 0; i < static_cast<int>(m_CustomDeck.size()); i++)
        {
            // Retrieve the card from the database
            Card card = m_CardDatabase.getCard(m_CustomDeck[i]);

            // Split the deck into two columns of 15 cards
            int column = i / 15;
            int row = i % 15;

            // Calculate the text position
            float x = 0.75f + column * 0.14f;
            float y = 0.30f + row * 0.028f;

            // Draw the card name
            drawDeckText(card.name, x, y, 26);
        }

        drawDeckText("ENTER - SAVE", 0.82f, 0.77f, 34);

        // Display the deck save status
        drawDeckText(m_DeckMessage, 0.82f, 0.72f, 22);

        drawDeckText("ESC - BACK", 0.187f, 0.898f, 34);

        // Display the deck builder keyboard controls
        drawDeckText(
            "WASD - Navigate   |   E - Add   |   X - Remove",
            0.50f, 0.898f, 28
        );

        // Set the card grid dimensions
        int columns = 5;
        int rows = 3;

        // Set the card size based on screen resolution
        float cardWidth = 145.0f * getScale();
        float cardHeight = cardWidth * 1.4f;

        // Get the number of available cards
        int cardCount = m_CardDatabase.getCardCount();

        // Display cards from the current scroll position
        int firstCard = m_DeckScrollRow * columns;

        for (int i = firstCard; i < cardCount && i < firstCard + columns * rows; i++)
        {
            // Calculate the card's row and column
            int column = i % columns;
            int row = (i / columns) - m_DeckScrollRow;

            // Calculate the card's position
            float x = width * 0.09f + column * width * 0.113f;
            float y = height * 0.23f + row * height * 0.19f;

            // Get and draw the card
            Card card = m_CardDatabase.getCard(i);
            card.draw(m_Window, x, y, cardWidth, cardHeight);

            // Highlight the selected card
            if (i == m_SelectedDeckCard)
            {
                sf::RectangleShape highlight(
                    sf::Vector2f(cardWidth, cardHeight)
                );

                highlight.setPosition(x, y);
                highlight.setFillColor(sf::Color::Transparent);
                highlight.setOutlineColor(sf::Color::Yellow);
                highlight.setOutlineThickness(4.0f * getScale());

                m_Window.draw(highlight);
            }
        }

    }
    else if (m_State == State::HowToPlay)
    {
        m_Window.clear(sf::Color(45, 30, 20));

        // Load the tutorial background texture
        static sf::Texture tutorialTexture;
        static bool tutorialLoaded =
            tutorialTexture.loadFromFile("assets/tutorial_background.png");

        // Draw the tutorial background
        if (tutorialLoaded)
        {
            sf::Sprite background(tutorialTexture);

            // Scale the background to fit the window
            background.setScale(
                float(m_Window.getSize().x) / tutorialTexture.getSize().x,
                float(m_Window.getSize().y) / tutorialTexture.getSize().y
            );

            m_Window.draw(background);
        }

        // Get the tutorial screen dimensions
        float width = m_Window.getSize().x;
        float height = m_Window.getSize().y;

        // Helper function for displaying tutorial text
        auto drawTutorialText = [&](std::string label, float x, float y, int size)
            {
                sf::Text text;
                text.setFont(m_CardFont);
                text.setString(label);
                text.setCharacterSize(size * getScale());
                text.setFillColor(sf::Color(65, 35, 15));
                // Improve readability on the parchment
                text.setStyle(sf::Text::Bold);
                text.setPosition(width * x, height * y);

                m_Window.draw(text);
            };

        // Display the title above the horizontal divider
        drawTutorialText("HOW TO PLAY", 0.40f, 0.075f, 50);

        // Display the battle controls
        drawTutorialText("CONTROLS", 0.16f, 0.25f, 44);

        drawTutorialText(
            "WASD / Arrows - Navigate\n"
            "E / M / ENTER - Play or attack\n"
            "X - Cancel attack\n"
            "I - Inspect card\n"
            "SPACE - End turn\n"
            "ESC - Surrender menu",
            0.16f, 0.32f, 30
        );

        // Display the basic game rules
        drawTutorialText("GAME RULES", 0.16f, 0.55f, 44);

        drawTutorialText(
            "Playing and attacking costs mana.\n"
            "Attack once per card each turn.\n"
            "Reduce the opponent to 0 HP.\n"
            "Win to unlock the next level.",
            0.16f, 0.62f, 28
        );

        // Display the example card heading
        drawTutorialText("UNDERSTANDING CARDS", 0.55f, 0.25f, 38);

        // Draw an example card using the existing artwork
        Card exampleCard("Archer", 3, 2, 2);

        exampleCard.draw(
            m_Window,
            width * 0.63f,
            height * 0.33f,
            230.0f * getScale(),
            322.0f * getScale()
        );

        // Explain the positions of the card statistics
        drawTutorialText("Top: Mana cost", 0.55f, 0.65f, 30);
        drawTutorialText("Left: Attack power", 0.55f, 0.70f, 30);
        drawTutorialText("Right: Defence", 0.55f, 0.75f, 30);

        // Display the return control
        drawTutorialText("ESC - BACK", 0.18f, 0.885f, 30);
    }
    else if (m_State == State::Battle)
    {
        m_Window.clear(sf::Color(30, 80, 30));

		// Draw the battle background image
        static sf::Texture backgroundTexture;
        static bool backgroundLoaded =
            backgroundTexture.loadFromFile("assets/battle_background.png");

        if (backgroundLoaded)
        {
            sf::Sprite backgroundSprite(backgroundTexture);

            backgroundSprite.setScale(
                static_cast<float>(m_Window.getSize().x) /
                backgroundTexture.getSize().x,

                static_cast<float>(m_Window.getSize().y) /
                backgroundTexture.getSize().y
            );

            m_Window.draw(backgroundSprite);
        }

        float scale = getScale();
        float height = static_cast<float>(m_Window.getSize().y);

        // Opponent's hand and board.
        drawHand(true);
        int selectedEnemyCard = -1;

        if (m_CombatState == CombatState::Attacking && !m_TargetPlayer)
        {
            selectedEnemyCard = m_TargetCard;
        }

        m_Battle.getPlayer2().getBoard().draw(
            m_Window,
            scale,
            310.0f * scale,
            -1,
            selectedEnemyCard);
        // Player's board and hand.
        /*m_Battle.getPlayer1().getBoard().draw(
            m_Window, scale, 550.0f * scale);
        drawHand(false);*/
        // Updated Player's board and hand rendering
        int selectedBoardCard = -1;
        int attackingBoardCard = -1;

        if (m_SelectionArea == SelectionArea::Board)
        {
            selectedBoardCard = m_SelectedBoardCard;
        }

        if (m_CombatState == CombatState::Attacking)
        {
            selectedBoardCard = m_AttackingCard;
            attackingBoardCard = -1;
        }

        m_Battle.getPlayer1().getBoard().draw(
            m_Window,
            scale,
            675.0f * scale,
            selectedBoardCard,
            attackingBoardCard);

        drawHand(false);

        // Draw portraits last so they sit in front of nearby cards.
        m_UI.draw(
            m_Window,
            m_Battle.getPlayer1().getLife(),
            m_Battle.getPlayer2().getLife(),
            m_Battle.getPlayer1Mana(),
            m_Battle.getPlayer2Mana(),
            m_Battle.getTurn() == Battle::Turn::Player1,
            scale,
            m_CombatState == CombatState::Attacking && m_TargetPlayer,
            static_cast<int>(m_Battle.getPlayer1().getDeck().getCards().size()),
            static_cast<int>(m_Battle.getPlayer2().getDeck().getCards().size())
        );

        // Debug display: active AI difficulty
        sf::Text aiText;
        aiText.setFont(m_CardFont);
        aiText.setString(
            std::string("AI: ") + m_AI.getDifficultyName() +
            "  [F3 to change]"
        );

        aiText.setCharacterSize(
            std::max(14u, static_cast<unsigned int>(22.0f * scale))
        );

        aiText.setFillColor(sf::Color::White);
        aiText.setOutlineColor(sf::Color::Black);
        aiText.setOutlineThickness(2.0f * scale);

        aiText.setPosition(
            20.0f * scale,
            20.0f * scale
        );

        m_Window.draw(aiText);

        /* Show direct attack target
        if (m_CombatState == CombatState::Attacking && m_TargetPlayer)
        {
            sf::Text targetText;
            targetText.setFont(m_CardFont);
            targetText.setString("TARGET: ENEMY PLAYER");
            targetText.setCharacterSize(
                std::max(18u, static_cast<unsigned int>(28.0f * scale)));
            targetText.setFillColor(sf::Color::Red);

            sf::FloatRect bounds = targetText.getLocalBounds();

            targetText.setPosition(
                (m_Window.getSize().x - bounds.width) / 2.0f,
                340.0f * scale);

            m_Window.draw(targetText);
        }
*/
        // Victory/Defeat message
        if (m_Battle.isGameOver())
        {
            float width = static_cast<float>(m_Window.getSize().x);
            float height = static_cast<float>(m_Window.getSize().y);

            sf::RectangleShape overlay(sf::Vector2f(width, height));
            overlay.setFillColor(sf::Color(0, 0, 0, 150));
            m_Window.draw(overlay);

            static sf::Texture resultTexture;
            static bool resultLoaded =
                resultTexture.loadFromFile("assets/WinLoose.png");

            if (resultLoaded)
            {
                sf::Sprite parchment(resultTexture);

                parchment.setScale(
                    width / resultTexture.getSize().x,
                    height / resultTexture.getSize().y
                );

                m_Window.draw(parchment);
            }

            sf::Text resultText;
            resultText.setFont(m_CardFont);
            resultText.setCharacterSize(72 * scale);
            resultText.setStyle(sf::Text::Bold);
            resultText.setFillColor(sf::Color(65, 30, 15));

            if (m_Battle.getPlayer2().getLife() <= 0)
                resultText.setString("VICTORY!");
            else
                resultText.setString("DEFEAT!");

            sf::FloatRect bounds = resultText.getLocalBounds();

            resultText.setOrigin(
                bounds.left + bounds.width / 2,
                bounds.top + bounds.height / 2
            );

            resultText.setPosition(
                width * 0.48f,
                height * 0.50f
            );

            m_Window.draw(resultText);

            // Display the instruction to return to level selection
            resultText.setString("PRESS ENTER TO CONTINUE");
            resultText.setCharacterSize(24 * scale);

            // Centre the instruction text
            sf::FloatRect continueBounds = resultText.getLocalBounds();

            resultText.setOrigin(
                continueBounds.left + continueBounds.width / 2,
                continueBounds.top + continueBounds.height / 2
            );

            // Position the instruction 
            resultText.setPosition(width * 0.50f, height * 0.55f);

            m_Window.draw(resultText);
        }

        // Draw the inspection panel on top of the game
        if (m_InspectingCard)
        {
            drawCardInspection();
        }
    }

	//temporary surrender menu overlay
    if (m_State == State::Battle && m_ShowSurrenderMenu)
    {
        float width = m_Window.getSize().x;
        float height = m_Window.getSize().y;

        sf::RectangleShape overlay(sf::Vector2f(width, height));
        overlay.setFillColor(sf::Color(0, 0, 0, 170));
        m_Window.draw(overlay);

        sf::Text text;
        text.setFont(m_CardFont);
        text.setCharacterSize(40 * getScale());

        std::string options[] = {
            "CONTINUE BATTLE",
            "GIVE UP"
        };

        for (int i = 0; i < 2; i++)
        {
            text.setString(options[i]);

            text.setFillColor(m_SelectedSurrenderOption == i
                ? sf::Color(255, 210, 100)
                : sf::Color::White);

            sf::FloatRect bounds = text.getLocalBounds();

            text.setOrigin(
                bounds.left + bounds.width / 2,
                bounds.top + bounds.height / 2
            );

            text.setPosition(
                width * 0.5f,
                height * (0.46f + i * 0.08f)
            );

            m_Window.draw(text);
        }
    }

    m_Window.display();
}