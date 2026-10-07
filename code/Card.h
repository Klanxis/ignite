#pragma once
#include <SFML/Graphics.hpp>
#include <map>

    

class Card
{
public:
    
    std::string name;
    int attack;
    int defense;
    int cost;

    sf::Sprite sprite;

    void draw(sf::RenderWindow& window);
};