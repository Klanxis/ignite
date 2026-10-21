#pragma once

#include "Player.h"

class Battle
{

public:
    enum class Turn
    {
        Player1,
        Player2
    };

    Battle();

    Player &getPlayer1();
    Player &getPlayer2();

    int getPlayer1Mana();
    int getPlayer2Mana();

    Turn getTurn();
    void endTurn();
    bool spendMana(int amount);

    void testDamage();

    bool playCard(int cardIndex);

	bool attackCard(int attackerIndex, int defenderIndex);
	bool attackPlayer(int attackerIndex);
	bool isGameOver();
private:
    Player m_Player1;
    Player m_Player2;

    int m_Player1Mana;
    int m_Player2Mana;

    int m_Player1Turn;
    int m_Player2Turn;

    Turn m_Turn;
};