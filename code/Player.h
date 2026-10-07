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
    Player();
    void drawCard();

    Deck &getDeck();
    Board &getBoard();

    int getLife();
    void takeDamage(int amount);
};