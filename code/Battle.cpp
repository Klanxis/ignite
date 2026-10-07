#include "Battle.h"

Battle::Battle()
    : m_Player1Mana(1),
      m_Player2Mana(0),
      m_Player1Turn(1),
      m_Player2Turn(0),
      m_Turn(Turn::Player1)
{
}
Battle::Turn Battle::getTurn()
{
    return m_Turn;
}
void Battle::endTurn()
{
    if (m_Turn == Turn::Player1)
    {

        m_Player2Turn++;
        m_Player2Mana = m_Player2Turn;
        if (m_Player2Turn > 9)
            m_Player2Mana = 9;

        m_Turn = Turn::Player2;
    }

    else
    {
        m_Player1Turn++;
        m_Player1Mana = m_Player1Turn;
        if (m_Player1Turn > 9)
            m_Player1Mana = 9;

        m_Turn = Turn::Player1;
    }
}

Player &Battle::getPlayer1()
{
    return m_Player1;
}

Player &Battle::getPlayer2()
{
    return m_Player2;
}

int Battle::getPlayer1Mana()
{
    return m_Player1Mana;
}

int Battle::getPlayer2Mana()
{
    return m_Player2Mana;
}

void Battle::testDamage()
{
    m_Player2.takeDamage(1);
}

bool Battle::spendMana(int amount)
{
    if (m_Turn == Turn::Player1)
    {
        if (m_Player1Mana < amount)

            return false;

        m_Player1Mana -= amount;
        return true;
    }
    if (m_Player2Mana < amount)

        return false;

    m_Player2Mana -= amount;
    return true;
}

bool Battle::playCard(const Card &card)
{
    if (!spendMana(card.cost))
        return false;

        if (m_Turn == Turn::Player1)
        m_Player1.getBoard().playCard(card);
    else
        m_Player2.getBoard().playCard(card);

    return true;
}