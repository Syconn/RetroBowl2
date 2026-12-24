//
// Created by Aidan on 12/21/2026.
//

#include "GameHUD.h"
#include "../gameplay/GameManager.h"
#include "SFML/Graphics/RectangleShape.hpp"

void GameHUD::render(sf::RenderWindow& window) {
    window.setView(window.getDefaultView());

    const sf::Vector2f screenSize = window.getView().getSize();

    sf::RectangleShape bar({screenSize.x, barHeight});
    bar.setPosition({0.f, 0.f});
    bar.setFillColor(sf::Color::Black);

    window.draw(bar);

    const std::string left = manager.leftText(); // Scoreboard
    const std::string center = manager.centerText(); // Qtr + Time
    const std::string right; // YDS + Down
    constexpr float scale = 2.f;

    font.draw(window, left, {padding, 12.5f}, scale);

    const sf::Vector2f centerSize = font.measure(center, scale);
    font.draw(window, center, {(screenSize.x - centerSize.x) / 2.f, 12.5f}, scale);

    const sf::Vector2f rightSize = font.measure(right, scale);
    font.draw(window, right, {screenSize.x - rightSize.x - padding, 12.5f}, scale);

    manager.resetDebugText();
}
