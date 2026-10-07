#include "Player.h"

Player::Player()
    : m_Life(20)
{
}

void Player::takeDamage(int amount)
{
    m_Life -= amount;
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