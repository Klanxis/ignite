#pragma once
#include <SFML/Graphics.hpp>
#include "Card.h"
#include <vector>
#include <memory>

class Board
{
private:
    std::vector<std::unique_ptr<Card>> m_Slots;

public:
    Board();
    void playCard(Card card);
    void removeCard(int index);
    void draw(sf::RenderWindow& window);
};