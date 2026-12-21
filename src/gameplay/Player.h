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

struct PlayerAttributes { // 1-10
    int special; // Throw Accuracy, Catching, Blocking, Tackling, etc
    int strength;
    int speed;
    int stamina;
};

struct GameAttributes {
    float stamina;
};

class Player {
public:
    Player();
    void setPosition(sf::Vector2f position);
    void render(sf::RenderTarget& target) const;
    void tick(float deltaTime);
private:
    PlayerVisual visual;
};