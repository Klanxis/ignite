#pragma once

#include "Battle.h"

class AI
{
public:
    enum class Difficulty
    {
        Easy = 1,
        Medium = 2,
        Hard = 3
    };

    AI();

    void takeTurn(Battle& battle);

    void nextDifficulty();
    Difficulty getDifficulty() const;
    const char* getDifficultyName() const;

private:
    Difficulty m_Difficulty;

    int m_TurnNumber;
    int m_DesiredBoardSize;

    void easyTurn(Battle& battle);
    void mediumTurn(Battle& battle);
    void hardTurn(Battle& battle);

    bool playFirstAffordable(Battle& battle);
    void playHighestAttackCards(Battle& battle, int maxBoardSize);

    void attackEnemyCards(Battle& battle);
    void attackEnemyPlayer(Battle& battle);
    void attackHighThreatCards(Battle& battle);
};