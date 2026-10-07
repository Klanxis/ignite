#include "Board.h"

Board::Board()
{
}
    void Board::playCard(Card card)
    {
        m_Slots.push_back(std::unique_ptr<Card>(new Card(card)));
    }


    void Board::draw(sf::RenderWindow& window)
{
    sf::RectangleShape cardShape(sf::Vector2f(100, 140));
    cardShape.setPosition(100, 400);

    window.draw(cardShape);
}
   /* void Board::draw(sf::RenderWindow& window)
    {
        for (std::size_t i = 0; i < m_Slots.size(); ++i)
        {
            
            sf::RectangleShape cardShape(sf::Vector2f(100, 140));
            cardShape.setPosition(100 + i * 110, 400);

            window.draw(cardShape);
        }
    }
        */