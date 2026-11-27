#include "Player.h"

Player::Player()
    : m_Life(20)
{
}

void Player::takeDamage(int amount)
{
    // Apply damage without allowing negative health
    m_Life -= amount;

    if (m_Life < 0)
    {
        m_Life = 0;
    }
}
Deck &Player::getDeck()
{
    return m_Deck;
}

Board &Player::getBoard()
{
    return m_Board;
}
int Player::getLife()
{
    return m_Life;
}

void Player::buildTestDeck(CardDatabase &database)
{
    for (int i = 0; i < 30; ++i)
    {
        m_Deck.addCard(database.getCard(i % database.getCardCount()));
    }
}