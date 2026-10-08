#pragma once
#include "Deck.h"
#include "Board.h"
#include "CardDatabase.h"

class Player
{
private:
    int m_Life;

    Deck m_Deck;
    Board m_Board;

public:
    Player();
    
    void drawCard();
    void takeDamage(int amount);
    void buildTestDeck(CardDatabase &database);

    Deck &getDeck();
    Board &getBoard();

    int getLife();
};