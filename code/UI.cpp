#include "UI.h"
#include <string>
#include <algorithm>

UI::UI()
{
    m_Font.loadFromFile("fonts/NewYork.ttf");
}

void UI::draw(
    sf::RenderWindow& window,
    int player1Life,
    int player2Life,
    int player1Mana,
    int player2Mana,
    bool player1Turn,
    float scale,
    bool directAttackTarget
)
{
    float width = static_cast<float>(window.getSize().x);
    float height = static_cast<float>(window.getSize().y);
    float centerX = width / 2.0f;

    float radius = 42.0f * scale;
    unsigned int fontSize =
        std::max(12u, static_cast<unsigned int>(18.0f * scale));

    // Draw text horizontally centred at a given position.
    auto drawCenteredText = [&](const std::string& value,
                                unsigned int size,
                                float y)
    {
        sf::Text text;
        text.setFont(m_Font);
        text.setCharacterSize(size);
        text.setFillColor(sf::Color::White);
        text.setString(value);

        sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin(
            bounds.left + bounds.width / 2.0f,
            bounds.top + bounds.height / 2.0f
        );
        text.setPosition(centerX, y);
        window.draw(text);
    };

    // Opponent portrait.
    sf::CircleShape opponentPortrait(radius);
    opponentPortrait.setPosition(centerX - radius, 18.0f * scale);
    opponentPortrait.setFillColor(sf::Color(65, 65, 85));
    opponentPortrait.setOutlineThickness(4.0f * scale);
    opponentPortrait.setOutlineColor(
        directAttackTarget ? sf::Color::Red :
        player1Turn ? sf::Color(100, 100, 100)
                    : sf::Color::Yellow
    );
    window.draw(opponentPortrait);

    drawCenteredText("PLAYER 2", fontSize, 112.0f * scale);
    drawCenteredText(
        "HP: " + std::to_string(player2Life),
        fontSize,
        136.0f * scale
    );

    sf::Text opponentMana;
    opponentMana.setFont(m_Font);
    opponentMana.setCharacterSize(fontSize);
    opponentMana.setFillColor(sf::Color::White);
    opponentMana.setString("M " + std::to_string(player2Mana));

    sf::FloatRect opponentManaBounds = opponentMana.getLocalBounds();
    opponentMana.setOrigin(
        opponentManaBounds.left + opponentManaBounds.width / 2.0f,
        opponentManaBounds.top + opponentManaBounds.height / 2.0f
    );
    opponentMana.setPosition(centerX, 18.0f * scale + radius);
    window.draw(opponentMana);

    // Player portrait.
    sf::CircleShape playerPortrait(radius);
    playerPortrait.setPosition(
        centerX - radius,
        height - radius * 2.0f - 18.0f * scale
    );
    playerPortrait.setFillColor(sf::Color(65, 85, 65));
    playerPortrait.setOutlineThickness(4.0f * scale);
    playerPortrait.setOutlineColor(
        player1Turn ? sf::Color::Yellow
                    : sf::Color(100, 100, 100)
    );
    window.draw(playerPortrait);

    drawCenteredText(
        "PLAYER 1",
        fontSize,
        height - 165.0f * scale
    );
    drawCenteredText(
        "HP: " + std::to_string(player1Life),
        fontSize,
        height - 140.0f * scale
    );

    sf::Text playerMana;
    playerMana.setFont(m_Font);
    playerMana.setCharacterSize(fontSize);
    playerMana.setFillColor(sf::Color::White);
    playerMana.setString("M " + std::to_string(player1Mana));

    sf::FloatRect playerManaBounds = playerMana.getLocalBounds();
    playerMana.setOrigin(
        playerManaBounds.left + playerManaBounds.width / 2.0f,
        playerManaBounds.top + playerManaBounds.height / 2.0f
    );
    playerMana.setPosition(
        centerX,
        height - radius - 18.0f * scale
    );
    window.draw(playerMana);
}