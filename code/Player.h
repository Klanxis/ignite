#pragma once
#include "Deck.h"
#include "Board.h"

class Player
{
private:
    int m_Life;

    Deck m_Deck;
    Board m_Board;

public:
    void drawCard();

    Deck& getDeck();
    Board& getBoard();

    int getLife();
    void takeDamage(int amount);
};