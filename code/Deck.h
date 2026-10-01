#pragma once
#include <SFML/Graphics.hpp>
#include "Card.h"





class Deck
{
public:
std::vector<Card> m_Cards;

    void addCard(const Card& card);
    void removeCard(int index);
    
    
};