#pragma once

#include <SFML/Graphics.hpp>
#include "Card.h"
#include <vector>
#include <memory>

class Board
{
private:
    std::vector<std::unique_ptr<Card>> m_Slots;
    sf::Font m_Font;

public:
    Board();

    void playCard(Card card);
    void removeCard(int index);

	int getCardsOnBoard() const; //The cards on the board at current moment

    void draw(
        sf::RenderWindow& window,
        float scale,
        float y,
        int selectedCard = -1 //No card selected by default
    );
};