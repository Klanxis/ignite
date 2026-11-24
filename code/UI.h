#pragma once
#include <SFML/Graphics.hpp>

class UI
{
public:
    UI();

    void draw(
        sf::RenderWindow& window,
        int player1Life,
        int player2Life,
        int player1Mana,
        int player2Mana,
        bool player1Turn,
        float scale,
        bool directAttackTarget,
        int player1DeckCount,
        int player2DeckCount
    );

private:
    sf::Font m_Font;
};