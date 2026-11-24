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
    bool hasAttacked;

    sf::Sprite sprite;

    Card(std::string name, int attack, int defense, int cost);

    void draw(sf::RenderWindow& window);

    void draw(sf::RenderWindow& window,
        float x, float y,
        float width, float height);
};