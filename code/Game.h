#pragma once

#include <SFML/Graphics.hpp>
#include "UI.h"
#include "Battle.h"
#include "CardDatabase.h"
#include "AI.h"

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
        HowToPlay,
        Battle
    };
	//Card selection area: Hand or Board
    enum class SelectionArea
    {
        Hand,
        Board
	};
    //Combat state of the game
    enum class CombatState
    {
        Passive,
		Attacking
    };

    int m_HandPosition;
    int m_selectedCard;
	SelectionArea m_SelectionArea;
	int m_SelectedBoardCard;
    State m_State;
	int m_SelectedMenuOption = 0; // 0: Start Game, 1: Deck Builder, 2: Exit
	bool m_ShowSurrenderMenu = false;// Flag to show the surrender menu
	int m_SelectedSurrenderOption = 0;// 0: Yes, 1: No
    CombatState m_CombatState;
	int m_AttackingCard;
	int m_TargetCard;
	bool m_TargetPlayer;
    // Card inspection
    bool m_InspectingCard;

    sf::RenderWindow m_Window;
    Battle m_Battle;
    AI m_AI;
    UI m_UI;

    sf::Font m_CardFont;
    CardDatabase m_CardDatabase;

    void processEvents();
    void playSelectedCard();
    void moveSelection(int direction);
	// Returns the currently selected card based on the selection area
    Card* getSelectedCard();
    void drawCardInspection();
    void update();
    void render();
    void drawHand(bool opponentHand);
    void startAttack();
    void confirmAttack();
    void resetBattle();

public:
    Game();
    void run();
};