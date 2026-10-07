#pragma once
#include <SFML/Graphics.hpp>

class UI
{
public:
    void draw(sf::RenderWindow& window, int player1Life, int player2Life, int mana, bool player1Turn);

    private:
    sf::Font m_Font;
    sf::Text m_Player1LifeText;
    sf::Text m_Player2LifeText;
    sf::Text m_ManaText;
};