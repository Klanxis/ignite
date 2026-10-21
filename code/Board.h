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
	void resetAttacks(); //Reset the attack status of all cards on the board

	int getCardsOnBoard() const; //The cards on the board at current moment
	Card* getCard(int index); //Get a card at a specific index

    void draw(
        sf::RenderWindow& window,
        float scale,
        float y,
        int selectedCard = -1, //No card selected by default
		int attackingCard = -1 //No card attacking by default
    );
};