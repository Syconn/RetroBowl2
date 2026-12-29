//
// Created by Aidan on 12/21/2026.
//

#include "GameManager.h"

GameManager::GameManager(Configuration &settings): hud(font, *this), settings(settings) {
    if (!font.loadFromFile("resources/fonts/retro_font.fnt")) throw std::runtime_error("Failed to load bitmap fonts");
}

void GameManager::startTimer() {
    time = 0.f;
    timerRunning = true;
}

void GameManager::endTimer() {
    timerRunning = false;
}

void GameManager::tick(const float deltaTime) {
    if (timerRunning) time += deltaTime;
}

void GameManager::renderWindow(sf::RenderWindow& window) {
    window.setView(window.getDefaultView());
    hud.render(window);
}

void GameManager::setDebugText(const std::string &text) {
    debugText = text;
}

void GameManager::resetDebugText() {
    debugText = "";
}

std::string GameManager::leftText() {
    if (!debugText.empty()) return debugText;
    return "";
}

std::string GameManager::centerText() const {
    return getTimerStr(time);
}