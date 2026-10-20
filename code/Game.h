#pragma once

#include <SFML/Graphics.hpp>
#include "UI.h"
#include "Battle.h"
#include "CardDatabase.h"

class Game
{
private:
    static constexpr float REFERENCE_WIDTH = 1920.0f;
    static constexpr float REFERENCE_HEIGHT = 1080.0f;

    float getScale() const;

    enum class State
    {
        MainMenu,
        WorldMap,
        DeckBuilder,
        Battle
    };
	//Card selection area: Hand or Board
    enum class SelectionArea
    {
        Hand,
        Board
	};

    int m_HandPosition;
    int m_selectedCard;
	SelectionArea m_SelectionArea;
	int m_SelectedBoardCard;
    State m_State;

    sf::RenderWindow m_Window;
    Battle m_Battle;
    UI m_UI;

    sf::Font m_CardFont;
    CardDatabase m_CardDatabase;

    void processEvents();
    void playSelectedCard();
    void moveSelection(int direction);
    void update();
    void render();
    void drawHand(bool opponentHand);

public:
    Game();
    void run();
};