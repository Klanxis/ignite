#include "Card.h"

Card::Card(std::string name, int attack, int defense, int cost)
    : name(name),
      attack(attack),
      defense(defense),
      cost(cost),
	  hasAttacked(false)
{
}

void Card::draw(sf::RenderWindow& window)
{
 
}