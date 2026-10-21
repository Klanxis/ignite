#include "AI.h"

void AI::takeTurn(Battle& battle)
{
    // Only act during Player 2's turn
    if (battle.getTurn() != Battle::Turn::Player2)
    {
        return;
    }

    if (battle.isGameOver())
    {
        return;
    }

    std::vector<Card>& cards =
        battle.getPlayer2().getDeck().getCards();

    int availableMana = battle.getPlayer2Mana();

    // Look through the deck for a card we can afford
    for (int i = 0; i < static_cast<int>(cards.size()); i++)
    {
        if (cards[i].cost <= availableMana)
        {
            // Play the affordable card
            battle.playCard(i);

            // Only play one card per turn for now
            break;
        }
    }

    // AI has finished its turn
    battle.endTurn();
}