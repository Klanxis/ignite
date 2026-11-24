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
}