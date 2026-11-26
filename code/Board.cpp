#include "Board.h"
#include <string>
#include <algorithm>

Board::Board()
{
    m_Font.loadFromFile("fonts/NewYork.ttf");
}

void Board::playCard(Card card)
{
    m_Slots.push_back(std::unique_ptr<Card>(new Card(card)));
}

//Get function to return the number of cards on the board
int Board::getCardsOnBoard() const 
{
    return static_cast<int>(m_Slots.size());
}

//Get a card at a specific index
Card* Board::getCard(int index)
{
    if (index < 0 || index >= static_cast<int>(m_Slots.size()))
    {
        return nullptr;
    }
    return m_Slots[index].get();
}
//Reset the attack status of all cards on the board
void Board::resetAttacks()
{
    for(size_t i = 0; i < m_Slots.size(); ++i)
    {
        m_Slots[i]->hasAttacked = false;
	}
}
//Remove a card from the board at a specific index
void Board::removeCard(int index)
{
    if (index < 0 || index >= static_cast<int>(m_Slots.size()))
    {
        return;
    }
    m_Slots.erase(m_Slots.begin() + index);
}

// Draw the cards on the board
void Board::draw(
    sf::RenderWindow& window,
    float scale,
    float y,
	int selectedCard,
	int attackingCard
)
{
    if (m_Slots.empty())
        return;

    float availableWidth = window.getSize().x * 0.62f;
    float count = static_cast<float>(m_Slots.size());

    float cardWidth = 160.0f * scale;
    float cardHeight = 224.0f * scale;

    float spacing = 30.0f * scale;

    if (count > 1)
    {
        spacing = std::min(
            spacing,
            (availableWidth - count * cardWidth) / (count - 1)
        );
    }

    float totalWidth =
        m_Slots.size() * cardWidth +
        (m_Slots.size() - 1) * spacing;

    float startX =
        (window.getSize().x - totalWidth) / 2.0f;

    unsigned int fontSize =
        static_cast<unsigned int>(14.0f * scale);

    for (std::size_t i = 0; i < m_Slots.size(); ++i)
    {
        float x = startX + i * (cardWidth + spacing);

        sf::RectangleShape cardShape(
            sf::Vector2f(cardWidth, cardHeight)
        );

        cardShape.setPosition(x, y);
        cardShape.setFillColor(sf::Color(225, 225, 225));
        cardShape.setOutlineThickness(2.0f * scale);
        cardShape.setOutlineColor(sf::Color::Black);
		//Highlight the selected card
        if (static_cast<int>(i) == selectedCard)
        {
            cardShape.setOutlineColor(sf::Color::Yellow);
			cardShape.setOutlineThickness(5.0f * scale);
		}
        //Highlight an attacking card
        if (static_cast<int>(i) == attackingCard)
        {
            cardShape.setOutlineColor(sf::Color::Red);
            cardShape.setOutlineThickness(5.0f * scale);
        }

        sf::Text cardText;
        cardText.setFont(m_Font);
        cardText.setCharacterSize(fontSize);
        cardText.setFillColor(sf::Color::Black);

        // Set the text to display the card's name, attack, defense, and cost
        cardText.setString(
            m_Slots[i]->name + "\n" +
            "Attack: " + std::to_string(m_Slots[i]->attack) + "\n" +
            "Defense: " + std::to_string(m_Slots[i]->defense) + "\n" +
            "Cost: " + std::to_string(m_Slots[i]->cost)
        );

        cardText.setPosition(
            x + 5.0f * scale,
            y + 5.0f * scale
        );

        window.draw(cardShape);
        m_Slots[i]->draw(window, x, y, cardWidth, cardHeight);
    }
}