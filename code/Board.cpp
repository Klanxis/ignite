#include "Board.h"

Board::Board()
{
    m_Font.loadFromFile("graphics/cards/fonts/NewYork.ttf");
}
void Board::playCard(Card card)
{
    m_Slots.push_back(std::unique_ptr<Card>(new Card(card)));
}

// Draw the cards on the board
void Board::draw(sf::RenderWindow &window)
{

    for (std::size_t i = 0; i < m_Slots.size(); ++i)
    {

        sf::RectangleShape cardShape(sf::Vector2f(100, 140));
        cardShape.setPosition(100 + i * 110, 400);

        sf::Text cardText;
        cardText.setFont(m_Font);
        cardText.setCharacterSize(14);
        cardText.setFillColor(sf::Color::Black);

        // Set the text to display the card's name, attack, defense, and cost
        cardText.setString(m_Slots[i]->name + "\n" +
                           "Attack: " + std::to_string(m_Slots[i]->attack) + "\n" +
                           "Defense: " + std::to_string(m_Slots[i]->defense) + "\n" +
                           "Cost: " + std::to_string(m_Slots[i]->cost));

        cardText.setPosition(105 + i * 110, 405);

        window.draw(cardShape);
        window.draw(cardText);
    }
}
