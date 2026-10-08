#pragma once
#include <SFML/Graphics.hpp>
#include <string>

    

class Card
{
public:
    
    std::string name;
    int attack;
    int defense;
    int cost;

    sf::Sprite sprite;

    Card(std::string name, int attack, int defense, int cost);
    void draw(sf::RenderWindow& window);
};