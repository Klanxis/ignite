#include "Card.h"
#include <map>

Card::Card(std::string name, int attack, int defense, int cost)
    : name(name),
    attack(attack),
    defense(defense),
    cost(cost),
    hasAttacked(false)
{
}

void Card::draw(sf::RenderWindow& window)
{
    window.draw(sprite);
}

void Card::draw(sf::RenderWindow& window,
    float x, float y,
    float width, float height)
{
    static std::map<std::string, sf::Texture> textures;

    std::string file = "assets/empty_card.png";

    if (name == "Archer")
        file = "assets/archer.png";
    else if (name == "Elf")
        file = "assets/elf.png";
    else if (name == "Fey")
        file = "assets/fey.png";

    if (textures.find(file) == textures.end())
    {
        if (!textures[file].loadFromFile(file))
        {
            textures.erase(file);
            return;
        }
    }

    sprite.setTexture(textures[file], true);
    sprite.setPosition(x, y);

    sprite.setScale(
        width / sprite.getLocalBounds().width,
        height / sprite.getLocalBounds().height
    );

    window.draw(sprite);

    const std::string numbers[] = {
    "zero", "one", "two", "three", "four",
    "five", "six", "seven", "eight", "nine"
    };

    auto drawNumber = [&](int value, float px, float py)
        {
            if (value < 0 || value > 9)
                return;

            std::string path = "assets/" + numbers[value] + ".png";

            if (textures.find(path) == textures.end())
            {
                if (!textures[path].loadFromFile(path))
                {
                    textures.erase(path);
                    return;
                }
            }

            sf::Sprite number;
            number.setTexture(textures[path]);

            float size = width * 0.15f;

            number.setScale(
                size / number.getLocalBounds().width,
                size / number.getLocalBounds().height
            );

            number.setOrigin(
                number.getLocalBounds().width / 2,
                number.getLocalBounds().height / 2
            );

            number.setPosition(x + width * px, y + height * py);

            window.draw(number);
        };

    drawNumber(cost, 0.485f, 0.095f);
    drawNumber(attack, 0.195f, 0.41f);
    drawNumber(defense, 0.82f, 0.41f);

    static sf::Font cardFont;
    static bool fontLoaded =
        cardFont.loadFromFile("fonts/NewYork.ttf");

    //automatically places each cards name inside template
    if (fontLoaded)
    {
        sf::Text nameText;

        nameText.setFont(cardFont);
        nameText.setString(name);
        nameText.setCharacterSize(width * 0.085f);
        nameText.setStyle(sf::Text::Bold);
        nameText.setFillColor(sf::Color(45, 25, 15));

        sf::FloatRect bounds = nameText.getLocalBounds();

        nameText.setOrigin(
            bounds.left + bounds.width / 2,
            bounds.top + bounds.height / 2
        );

        nameText.setPosition(
            x + width * 0.495f,
            y + height * 0.595f
        );

        window.draw(nameText);

        //fills the blank space with the cards stats
        sf::Text descriptionText;
        descriptionText.setFont(cardFont);
        descriptionText.setCharacterSize(width * 0.065f);
        descriptionText.setFillColor(sf::Color(45, 25, 15));

        descriptionText.setString(
            "Attack: " + std::to_string(attack) +
            "\nHealth: " + std::to_string(defense) +
            "\nMana Cost: " + std::to_string(cost)
        );

        sf::FloatRect descBounds =
            descriptionText.getLocalBounds();

        descriptionText.setOrigin(
            descBounds.left + descBounds.width / 2,
            descBounds.top + descBounds.height / 2
        );

        descriptionText.setPosition(
            x + width * 0.50f,
            y + height * 0.745f
        );

        window.draw(descriptionText);
    }
}