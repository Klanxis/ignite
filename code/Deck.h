#pragma once
#include <SFML/Graphics.hpp>
#include "Card.h"
#include <vector>

class Deck
{
private:
    std::vector<Card> m_Cards;

public:
    void addCard(const Card &card);
    Card removeCard(int index);
    void draw(sf::RenderWindow &window);

    std::vector<Card> &getCards();
};