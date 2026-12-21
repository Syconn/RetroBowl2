//
// Created by Aidan on 12/20/2026.
//

#pragma once
#include "SFML/Graphics.hpp"

inline constexpr unsigned int X_SIZE = 11;
inline constexpr unsigned int Y_SIZE = 18;

struct PlayerVisual {
    sf::RectangleShape body;
};

enum class Position {
    QB,
    TE,
    HB,
    WR,
    DE,
    DL,
    CB,
    K
};

enum class MovementMode {
    OFFENSE,
    DEFENSE,
    SPECIAL_TEAMS
};

struct GameAttributes {
    float gameStamina;
    MovementMode mode;
};

struct PlayerAttributes { // 1-10
    std::string name;
    std::string state;
    std::string college;
    int age;
    float health;

    int special; // Throw Accuracy, Catching, Blocking, Tackling, etc
    int strength;
    int speed;
    int stamina;

    Position position;
    GameAttributes gameAttributes;
};

class Player {
public:
    Player();
    void setPosition(sf::Vector2f position);
    void render(sf::RenderTarget& target) const;
    void tick(float deltaTime);
private:
    PlayerVisual visual;
    PlayerAttributes attributes;
};