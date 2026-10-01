#pragma once
#include <SFML/Graphics.hpp>

class UI
{
public:
    void draw(sf::RenderWindow& window);
    private:
    sf::Font m_Font;
    sf::Text m_Player1LifeText;
    sf::Text m_Player2LifeText;
};