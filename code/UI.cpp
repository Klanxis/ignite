#include "UI.h"

void UI::draw(sf::RenderWindow &window, int player1Life, int player2Life, int mana, bool player1Turn)
{
    sf::Font font;
    font.loadFromFile("graphics/cards/fonts/NewYork.ttf");

    sf::Text player1Text;
    player1Text.setFont(font);
    player1Text.setCharacterSize(24);
    player1Text.setString("Player 1 HP: " + std::to_string(player1Life));
    player1Text.setPosition(20, 20);

    sf::Text player2Text;
    player2Text.setFont(font);
    player2Text.setCharacterSize(24);
    player2Text.setString("Player 2 HP: " + std::to_string(player2Life));
    player2Text.setPosition(20, 60);

    sf::Text manaText;
    manaText.setFont(font);
    manaText.setCharacterSize(24);
    manaText.setString("Mana: " + std::to_string(mana));
    manaText.setPosition(20, 100);

    sf::Text turnText;
    turnText.setFont(font);
    turnText.setCharacterSize(24);
    if (player1Turn)
        turnText.setString("Player 1's Turn");
    else
        turnText.setString("Player 2's Turn");
    turnText.setPosition(20, 140);

    window.draw(player1Text);
    window.draw(player2Text);
    window.draw(manaText);
    window.draw(turnText);
}