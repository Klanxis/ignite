#include "CardDatabase.h"
#include <fstream>
#include <sstream>

// Load cards from a file. Each line in the file should have the format: cost,name,attack,defense
bool CardDatabase::loadFromFile(const std::string &filename)
{
    std::ifstream file(filename);

    if (!file.is_open())
        return false;

    std::string line;

    while (std::getline(file, line))
    {
        std::stringstream stream(line);

        std::string cost;
        std::string name;
        std::string attack;
        std::string defense;

        std::getline(stream, cost, ',');
        std::getline(stream, name, ',');
        std::getline(stream, attack, ',');
        std::getline(stream, defense, ',');

        m_Cards.push_back(Card{
            name,
            std::stoi(attack),
            std::stoi(defense),
            std::stoi(cost)});

        
    }
    return true;
}
    Card CardDatabase::getCard(int index)
    {
        return m_Cards[index];
    }

    int CardDatabase::getCardCount()
    {
        return m_Cards.size();
    }