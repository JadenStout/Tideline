#pragma once

#include "GameState.h"
#include "StateManager.h"
#include "Ui.h"
#include <SFML/Graphics.hpp>
#include <vector>

class SplashScreenState : public GameState {
private:
    StateManager& state_manager;
    sf::RenderWindow& window;
    Ui ui;

public:
    SplashScreenState(
        StateManager& manager,
        sf::RenderWindow& game_window,
        std::vector<sf::Texture>& textures
    );

    void handleEvent(const sf::Event& event) override;
    void update(float delta_time) override;
    void draw(sf::RenderWindow& window) override;
};