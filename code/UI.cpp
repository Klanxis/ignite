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
    bool directAttackTarget,
    int player1DeckCount,
    int player2DeckCount)
{
    float width = static_cast<float>(window.getSize().x);
    float height = static_cast<float>(window.getSize().y);

	// Draw the player panels
    static sf::Texture panelTexture;
    static bool panelLoaded =
        panelTexture.loadFromFile("assets/player_panel.png");

    if (!panelLoaded)
        return;

    auto drawText = [&](std::string value, float x,
        float y, unsigned int size)
        {
            sf::Text text;
            text.setFont(m_Font);
            text.setString(value);
            text.setCharacterSize(size);
            text.setFillColor(sf::Color(255, 235, 205));
            text.setStyle(sf::Text::Bold);
            text.setOutlineColor(sf::Color(45, 25, 10));
            text.setOutlineThickness(0.8f);

            sf::FloatRect bounds = text.getLocalBounds();

            text.setOrigin(
                bounds.left + bounds.width / 2,
                bounds.top + bounds.height / 2
            );

            text.setPosition(x, y);
            window.draw(text);
        };
    
    auto drawPanel = [&](float offsetY, int health,
        int mana, std::string name)
        {
            sf::Sprite panel(panelTexture);

            panel.setScale(
                width / panelTexture.getSize().x,
                height / panelTexture.getSize().y
            );

            panel.setPosition(0, offsetY);
            window.draw(panel);

			// Draw the highlight for the active player or targeted player
            bool isPlayer1 = offsetY > 0;
            bool isActive = isPlayer1 ? player1Turn : !player1Turn;
            bool isTargeted = !isPlayer1 && directAttackTarget;

            if (isActive || isTargeted)
            {
                sf::RectangleShape highlight(
                    sf::Vector2f(width * 0.132f, height * 0.335f)
                );

                highlight.setPosition(
                    width * 0.019f,
                    height * 0.070f + offsetY
                );

                highlight.setFillColor(sf::Color::Transparent);
                highlight.setOutlineThickness(3.0f * scale);

                highlight.setOutlineColor(
                    isTargeted ? sf::Color(220, 50, 40)
                    : sf::Color(225, 190, 85)
                );

                window.draw(highlight);
            }

            // Player name
            drawText(name,
                width * 0.086f,
                height * 0.103f + offsetY,
                24 * scale);

            // Mana number inside orb
            drawText(std::to_string(mana),
                width * 0.086f,
                height * 0.192f + offsetY,
                42 * scale);

            // Health number
            drawText(std::to_string(health) + " HP",
                width * 0.094f,
                height * 0.360f + offsetY,
                24 * scale);
        };

    drawPanel(0, player2Life, player2Mana, "PLAYER 2");

    drawPanel(height * 0.492f,
        player1Life, player1Mana, "PLAYER 1");

	// Draw the controls and turn indicators
    static sf::Texture controlsTexture;
    static sf::Texture playerTurnTexture;
    static sf::Texture opponentTurnTexture;

    static bool controlsLoaded =
        controlsTexture.loadFromFile("assets/controls.png");

    static bool playerTurnLoaded =
        playerTurnTexture.loadFromFile("assets/playerturn.png");

    static bool opponentTurnLoaded =
        opponentTurnTexture.loadFromFile("assets/opponent.png");

    auto drawOverlay = [&](sf::Texture& texture)
        {
            sf::Sprite sprite(texture);

            sprite.setScale(
                width / texture.getSize().x,
                height / texture.getSize().y
            );

            window.draw(sprite);
        };

    if (controlsLoaded)
        drawOverlay(controlsTexture);

    if (player1Turn && playerTurnLoaded)
        drawOverlay(playerTurnTexture);

    if (!player1Turn && opponentTurnLoaded)
        drawOverlay(opponentTurnTexture);

	// Draw the turn indicator text
    drawText(
        player1Turn ? "YOUR TURN" : "ENEMY TURN",
        width * 0.895f,
        height * 0.429f,
        16 * scale
    );

    drawText("CONTROLS",
        width * 0.895f, height * 0.465f, 18 * scale);

    drawText("WASD",
        width * 0.874f, height * 0.500f, 13 * scale);
    drawText("Select",
        width * 0.912f, height * 0.500f, 15 * scale);

    drawText("E",
        width * 0.874f, height * 0.531f, 16 * scale);
    drawText("Play/Hit",
        width * 0.912f, height * 0.531f, 15 * scale);

    drawText("X",
        width * 0.874f, height * 0.562f, 16 * scale);
    drawText("Cancel",
        width * 0.912f, height * 0.562f, 15 * scale);

    drawText("I",
        width * 0.874f, height * 0.592f, 16 * scale);
    drawText("Inspect",
        width * 0.912f, height * 0.592f, 15 * scale);

    drawText("SPACE",
        width * 0.874f, height * 0.624f, 12 * scale);
    drawText("End Turn",
        width * 0.912f, height * 0.624f, 15 * scale);

    static sf::Texture deckTexture;
    static bool deckLoaded =
        deckTexture.loadFromFile("assets/card_back.png");

	// Draw the deck representation
    if (deckLoaded)
    {
        auto drawDeck = [&](float y, int count)
            {
                float cardWidth = width * 0.065f;
                float cardHeight = cardWidth * 1.4f;

                for (int i = 2; i >= 0; i--)
                {
                    sf::Sprite deckCard(deckTexture);

                    deckCard.setScale(
                        cardWidth / deckTexture.getSize().x,
                        cardHeight / deckTexture.getSize().y
                    );

                    deckCard.setPosition(
                        width * 0.865f + i * 5 * scale,
                        y - i * 5 * scale
                    );

                    window.draw(deckCard);
                }

                drawText(std::to_string(count) + " CARDS",
                    width * 0.898f,
                    y + cardHeight + 20 * scale,
                    20 * scale);
            };

        drawDeck(height * 0.13f, player2DeckCount);
        drawDeck(height * 0.71f, player1DeckCount);
    }
}