#pragma once

#include "GameState.h"
#include "StateManager.h"
#include "Player.h"
#include "PhysicsObject.h"
#include "Ui.h"
#include <SFML/Graphics.hpp>
#include <vector>

class PlayState : public GameState {
private:
    StateManager& state_manager;
    sf::RenderWindow& window;

    Player player;
    PhysicsObject box;
    Ui ui;

    std::vector<Tile> tiles;

    sf::View camera;
    sf::RectangleShape tile_preview;

    sf::Vector2f control_speed = { 0.f, 0.f };

    float tile_size = 64.f;
    int tile_texture_index = 2;

    bool pick_up_key_buffer = true;

    std::vector<sf::Texture>& textures;

    void newTile(
        sf::Vector2f grid_position,
        const sf::Texture& texture
    );

    void removeTileAt(sf::Vector2f world_position);

public:
    PlayState(
        StateManager& manager,
        sf::RenderWindow& game_window,
        std::vector<sf::Texture>& loaded_textures
    );

    void handleEvent(const sf::Event& event) override;
    void update(float delta_time) override;
    void draw(sf::RenderWindow& window) override;
};