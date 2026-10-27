#include "AI.h"
#include <algorithm>
#include <vector>

AI::AI()
    : m_Difficulty(Difficulty::Easy),
    m_TurnNumber(0),
    m_DesiredBoardSize(0)
{
}

void AI::nextDifficulty()
{
    switch (m_Difficulty)
    {
    case Difficulty::Easy:
        m_Difficulty = Difficulty::Medium;
        break;

    case Difficulty::Medium:
        m_Difficulty = Difficulty::Hard;
        break;

    case Difficulty::Hard:
        m_Difficulty = Difficulty::Easy;
        break;
    }
}

AI::Difficulty AI::getDifficulty() const
{
    return m_Difficulty;
}

const char* AI::getDifficultyName() const
{
    switch (m_Difficulty)
    {
    case Difficulty::Easy:
        return "EASY - LEVEL 1";

    case Difficulty::Medium:
        return "MEDIUM - LEVEL 2";

    case Difficulty::Hard:
        return "HARD - LEVEL 3";
    }

    return "UNKNOWN";
}

void AI::takeTurn(Battle& battle)
{
    if (battle.getTurn() != Battle::Turn::Player2 ||
        battle.isGameOver())
    {
        return;
    }

    m_TurnNumber++;

    // Support switching difficulty after round 4
    if (m_TurnNumber > 4 && m_DesiredBoardSize == 0)
    {
        m_DesiredBoardSize = std::max(
            1,
            battle.getPlayer2().getBoard().getCardsOnBoard()
        );
    }

    // Choose which AI algorithm to execute
    switch (m_Difficulty)
    {
    case Difficulty::Easy:
        easyTurn(battle);
        break;

    case Difficulty::Medium:
        mediumTurn(battle);
        break;

    case Difficulty::Hard:
        hardTurn(battle);
        break;
    }

    // Return control to the human player
    if (!battle.isGameOver())
    {
        battle.endTurn();
    }
}

void AI::easyTurn(Battle& battle)
{
    // Play the first card we can afford
    playFirstAffordable(battle);

    // Attack enemy cards first
    attackEnemyCards(battle);
}

void AI::mediumTurn(Battle& battle)
{
    Board& board = battle.getPlayer2().getBoard();

    if (m_TurnNumber <= 4)
    {
        // Build the board with high-attack cards
        playHighestAttackCards(battle, -1);

        if (m_TurnNumber == 4)
        {
            // Save the board size for future replacements
            m_DesiredBoardSize =
                std::max(1, board.getCardsOnBoard());
        }
    }
    else
    {
        // After round 4, only replace missing cards
        playHighestAttackCards(battle, m_DesiredBoardSize);
    }

    // Start directly attacking the player from round 4
    if (m_TurnNumber >= 4)
    {
        attackEnemyPlayer(battle);
    }
}

void AI::hardTurn(Battle& battle)
{
    Board& aiBoard = battle.getPlayer2().getBoard();
    Board& playerBoard = battle.getPlayer1().getBoard();

    // Build the board during the first four turns
    if (m_TurnNumber <= 4)
    {
        playHighestAttackCards(battle, -1);

        if (m_TurnNumber == 4)
        {
            m_DesiredBoardSize =
                std::max(1, aiBoard.getCardsOnBoard());
        }
    }
    else
    {
        // Replace defeated cards when possible
        playHighestAttackCards(battle, m_DesiredBoardSize);
    }

    // If the player has no cards, attack directly immediately
    if (playerBoard.getCardsOnBoard() == 0)
    {
        attackEnemyPlayer(battle);
        return;
    }

    // From round 4, use threat-based targeting
    if (m_TurnNumber >= 4)
    {
        attackHighThreatCards(battle);

        if (!battle.isGameOver())
        {
            attackEnemyPlayer(battle);
        }
    }
}

bool AI::playFirstAffordable(Battle& battle)
{
    std::vector<Card>& cards =
        battle.getPlayer2().getDeck().getCards();

    int availableMana = battle.getPlayer2Mana();

    for (int i = 0; i < static_cast<int>(cards.size()); i++)
    {
        if (cards[i].cost <= availableMana)
        {
            return battle.playCard(i);
        }
    }

    return false;
}

void AI::playHighestAttackCards(Battle& battle, int maxBoardSize)
{
    Board& board = battle.getPlayer2().getBoard();

    while (!battle.isGameOver())
    {
        if (maxBoardSize >= 0 &&
            board.getCardsOnBoard() >= maxBoardSize)
        {
            break;
        }

        std::vector<Card>& cards =
            battle.getPlayer2().getDeck().getCards();

        int availableMana = battle.getPlayer2Mana();

        int bestCard = -1;
        int highestAttack = -1;

        // Find the strongest card we can afford
        for (int i = 0; i < static_cast<int>(cards.size()); i++)
        {
            if (cards[i].cost <= availableMana &&
                cards[i].attack > highestAttack)
            {
                highestAttack = cards[i].attack;
                bestCard = i;
            }
        }

        // No affordable cards remain
        if (bestCard == -1)
        {
            break;
        }

        if (!battle.playCard(bestCard))
        {
            break;
        }
    }
}

void AI::attackEnemyCards(Battle& battle)
{
    Board& aiBoard = battle.getPlayer2().getBoard();
    Board& playerBoard = battle.getPlayer1().getBoard();

    int attackerIndex = 0;

    while (attackerIndex < aiBoard.getCardsOnBoard() &&
        !battle.isGameOver())
    {
        Card* attacker = aiBoard.getCard(attackerIndex);

        if (attacker == nullptr || attacker->hasAttacked)
        {
            attackerIndex++;
            continue;
        }

        if (playerBoard.getCardsOnBoard() == 0)
        {
            battle.attackPlayer(attackerIndex);
        }
        else
        {
            // Prefer a card the attacker can destroy
            int targetIndex = 0;

            for (int i = 0; i < playerBoard.getCardsOnBoard(); i++)
            {
                Card* defender = playerBoard.getCard(i);

                if (defender != nullptr &&
                    attacker->attack >= defender->defense)
                {
                    targetIndex = i;
                    break;
                }
            }

            battle.attackCard(attackerIndex, targetIndex);
        }

        attackerIndex++;
    }
}

void AI::attackEnemyPlayer(Battle& battle)
{
    Board& aiBoard = battle.getPlayer2().getBoard();

    for (int i = 0; i < aiBoard.getCardsOnBoard(); i++)
    {
        if (battle.isGameOver())
        {
            break;
        }

        Card* attacker = aiBoard.getCard(i);

        if (attacker != nullptr && !attacker->hasAttacked)
        {
            battle.attackPlayer(i);
        }
    }
}

void AI::attackHighThreatCards(Battle& battle)
{
    Board& aiBoard = battle.getPlayer2().getBoard();
    Board& playerBoard = battle.getPlayer1().getBoard();

    for (int i = 0; i < aiBoard.getCardsOnBoard(); i++)
    {
        if (battle.isGameOver())
        {
            break;
        }

        Card* attacker = aiBoard.getCard(i);

        if (attacker == nullptr || attacker->hasAttacked)
        {
            continue;
        }

        int targetIndex = -1;
        int highestThreat = 2;

        // Prefer a threatening card we can destroy
        for (int j = 0; j < playerBoard.getCardsOnBoard(); j++)
        {
            Card* defender = playerBoard.getCard(j);

            if (defender == nullptr || defender->attack <= 2)
            {
                continue;
            }

            if (attacker->attack >= defender->defense &&
                defender->attack > highestThreat)
            {
                targetIndex = j;
                highestThreat = defender->attack;
            }
        }

        // If none can be destroyed, target the strongest threat
        if (targetIndex == -1)
        {
            for (int j = 0; j < playerBoard.getCardsOnBoard(); j++)
            {
                Card* defender = playerBoard.getCard(j);

                if (defender != nullptr &&
                    defender->attack > highestThreat)
                {
                    targetIndex = j;
                    highestThreat = defender->attack;
                }
            }
        }

        if (targetIndex != -1)
        {
            battle.attackCard(i, targetIndex);
        }
    }
}
    


