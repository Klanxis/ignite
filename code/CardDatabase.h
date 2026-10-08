#pragma once

#include "Card.h"
#include <vector>
#include <string>

class CardDatabase
{
private:
    std::vector<Card> m_Cards;

public:
    bool loadFromFile(const std::string &filename);
    Card getCard(int index);

    int getCardCount();
};