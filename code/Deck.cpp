#include "Deck.h"

void Deck::addCard(const Card &card)
{
    m_Cards.push_back(card);
}

Card Deck::removeCard(int index)
{
    Card card = m_Cards[index];
        m_Cards.erase(m_Cards.begin() + index);
        return card;

}

std::vector<Card> &Deck::getCards()
{
    return m_Cards;
}

void Deck::draw(sf::RenderWindow &window)
{
    for (std::size_t i = 0; i < m_Cards.size(); ++i)
    {
        sf::RectangleShape cardShape(sf::Vector2f(60, 90));
        cardShape.setPosition(10 + i * 25, 400);
        window.draw(cardShape);
    }
}