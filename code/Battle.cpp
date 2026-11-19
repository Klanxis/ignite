#include "Battle.h"
#include <random>


Battle::Battle()
    : m_Player1Mana(0),
    m_Player2Mana(0),
    m_Player1Turn(0),
    m_Player2Turn(0),
    m_Turn(Turn::Player1)
{
    // Generate a random result: 0 or 1
    std::random_device rd;
    std::mt19937 generator(rd());
    std::uniform_int_distribution<int> coinFlip(0, 1);

    int result = coinFlip(generator);

    if (result == 0)
    {
        // Player goes first
        m_Turn = Turn::Player1;
        m_Player1Turn = 1;
        m_Player1Mana = 1;
    }
    else
    {
        // AI goes first
        m_Turn = Turn::Player2;
        m_Player2Turn = 1;
        m_Player2Mana = 1;
    }
}

Battle::Turn Battle::getTurn()
{
    return m_Turn;
}

// End the current turn and switch to the other player
void Battle::endTurn()
{
    if (isGameOver())
    {
        return;
    }

    if (m_Turn == Turn::Player1)
    {
        m_Player2Turn++;
        m_Player2Mana = m_Player2Turn;

        if (m_Player2Turn > 9)
        {
            m_Player2Mana = 9;
        }

        m_Turn = Turn::Player2;

        // Reset attacks for the incoming player
        m_Player2.getBoard().resetAttacks();
    }
    else
    {
        m_Player1Turn++;
        m_Player1Mana = m_Player1Turn;

        if (m_Player1Turn > 9)
        {
            m_Player1Mana = 9;
        }

        m_Turn = Turn::Player1;

        // Reset attacks for the incoming player
        m_Player1.getBoard().resetAttacks();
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

// Spend mana for the current player. Returns true if successful, false if not enough mana.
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

// Play a card from the current player's hand. Returns true if successful, false if not enough mana or invalid card index. 
bool Battle::playCard(int cardIndex)
{
    Player& player = (m_Turn == Turn::Player1)
        ? m_Player1 : m_Player2;

    int cardCount = static_cast<int>(
        player.getDeck().getCards().size());

    if (cardIndex < 0 || cardIndex >= cardCount)
    {
        return false;
    }

    Card& card = player.getDeck().getCards()[cardIndex];

    if (!spendMana(card.cost))
    {
        return false;
    }

    Card playedCard = player.getDeck().removeCard(cardIndex);
    playedCard.hasAttacked = false;
    player.getBoard().playCard(playedCard);

    return true;
}

bool Battle::attackCard(int attackerIndex, int defenderIndex)
{
    if (isGameOver())
    {
        return false;
    }

    Player& attacker = (m_Turn == Turn::Player1)
        ? m_Player1 : m_Player2;

    Player& defender = (m_Turn == Turn::Player1)
        ? m_Player2 : m_Player1;

    Card* attackingCard = attacker.getBoard().getCard(attackerIndex);
    Card* defendingCard = defender.getBoard().getCard(defenderIndex);

    if (attackingCard == nullptr || defendingCard == nullptr)
    {
        return false;
    }

    if (attackingCard->hasAttacked)
    {
        return false;
    }

    if (!spendMana(attackingCard->cost))
    {
        return false;
    }

    attackingCard->hasAttacked = true;

    if (attackingCard->attack >= defendingCard->defense)
    {
        defender.getBoard().removeCard(defenderIndex);
    }

    return true;
}

bool Battle::attackPlayer(int attackerIndex)
{
    if (isGameOver())
    {
        return false;
    }

    Player& attacker = (m_Turn == Turn::Player1)
        ? m_Player1 : m_Player2;

    Player& defender = (m_Turn == Turn::Player1)
        ? m_Player2 : m_Player1;

    Card* attackingCard =
        attacker.getBoard().getCard(attackerIndex);

    if (attackingCard == nullptr)
    {
        return false;
    }

    // A card can only attack once per turn
    if (attackingCard->hasAttacked)
    {
        return false;
    }

    // Check and deduct mana
    if (!spendMana(attackingCard->cost))
    {
        return false;
    }

    attackingCard->hasAttacked = true;

    // Deal damage directly to the opponent
    defender.takeDamage(attackingCard->attack);

    return true;
}

bool Battle::isGameOver()
{
    if (m_Player1.getLife() <= 0 ||
        m_Player2.getLife() <= 0)
    {
        return true;
    }

    return false;
}

/*
{
    if (!spendMana(card.cost))
        return false;

        if (m_Turn == Turn::Player1)
        m_Player1.getBoard().playCard(card);
    else
        m_Player2.getBoard().playCard(card);

    return true;
}
    */