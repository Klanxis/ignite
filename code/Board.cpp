#include "Board.h"
#include <string>

Board::Board()
{
    m_Font.loadFromFile("fonts/NewYork.ttf");
}

void Board::playCard(Card card)
{
    m_Slots.push_back(std::unique_ptr<Card>(new Card(card)));
}

// Draw the cards on the board
void Board::draw(
    sf::RenderWindow& window,
    float scale,
    float y
)
{
    if (m_Slots.empty())
        return;

    float cardWidth = 100.0f * scale;
    float cardHeight = 140.0f * scale;
    float spacing = 10.0f * scale;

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
        window.draw(cardText);
    }
}