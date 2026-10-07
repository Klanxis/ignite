#pragma once

#include <SFML/Graphics.hpp>
#include "UI.h"
#include "Battle.h"

class Game

{
private:
    enum class State
    {
        MainMenu,
        WorldMap,
        DeckBuilder,
        Battle
    };

    State m_State;

    sf::RenderWindow m_Window;

    Battle m_Battle;

    UI m_UI;

    void processEvents();
    void update();
    void render();

public:
    Game();
    void run();
};