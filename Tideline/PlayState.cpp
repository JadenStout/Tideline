#include "PlayState.h"
#include <cmath>
#include <iostream>

PlayState::PlayState(
    StateManager& manager,
    sf::RenderWindow& game_window,
    std::vector<sf::Texture>& loaded_textures
)
    : state_manager(manager),
    window(game_window),
    player(loaded_textures[0], 640.f, 300.f),
    box(loaded_textures[1], 300.f, 100.f, 52.f, 40.f),
    ui(loaded_textures),
    camera(game_window.getDefaultView()),
    textures(loaded_textures)
{
    player.setIdle();

    // Basic ground
    tiles.emplace_back(textures[2], 0.f, 640.f, 1080.f, 64.f);

    tile_preview.setSize({ 64.f, 64.f });
    tile_preview.setFillColor(sf::Color(255, 0, 0, 70));
    tile_preview.setOutlineColor(sf::Color(180, 0, 0, 150));
    tile_preview.setOutlineThickness(2.f);
}

void PlayState::newTile(
    sf::Vector2f grid_position,
    const sf::Texture& texture
) {
    bool tile_already_exists = false;

    for (const Tile& tile : tiles) {
        if (tile.sprite.getPosition() == grid_position) {
            tile_already_exists = true;
            break;
        }
    }

    bool inside_window =
        grid_position.x >= 0.f &&
        grid_position.y >= 0.f &&
        grid_position.x < 1080.f &&
        grid_position.y < 640.f;

    if (!tile_already_exists && inside_window) {
        tiles.emplace_back(
            texture,
            grid_position.x,
            grid_position.y,
            tile_size,
            tile_size
        );
    }
}

void PlayState::removeTileAt(sf::Vector2f world_position) {
    for (auto it = tiles.begin(); it != tiles.end(); ++it) {
        if (it->sprite.getGlobalBounds().contains(world_position)) {
            tiles.erase(it);
            return;
        }
    }
}

void PlayState::handleEvent(const sf::Event& event) {
    sf::Vector2f mouse_world = window.mapPixelToCoords(
        sf::Mouse::getPosition(window),
        camera
    );

    sf::Vector2f mouse_screen = window.mapPixelToCoords(
        sf::Mouse::getPosition(window),
        window.getDefaultView()
    );

    if (const auto* mouse_pressed =
        event.getIf<sf::Event::MouseButtonPressed>()) {

        if (mouse_pressed->button == sf::Mouse::Button::Left) {
            // Only interact with UI if the tile menu is open.
            if (ui.tile_selection_screen &&
                ui.isButtonClicked(0, mouse_screen)) {

                tile_texture_index = 2;
            }
            else {
                newTile(
                    tile_preview.getPosition(),
                    textures[tile_texture_index]
                );
            }
        }

        if (mouse_pressed->button == sf::Mouse::Button::Right) {
            removeTileAt(mouse_world);
        }
    }

    if (const auto* key_pressed =
        event.getIf<sf::Event::KeyPressed>()) {

        if (key_pressed->code == sf::Keyboard::Key::G) {
            ui.tile_selection_screen = !ui.tile_selection_screen;
        }

        // Go back to splash screen.
        if (key_pressed->code == sf::Keyboard::Key::Escape) {
            state_manager.setState(0);
        }

        if (key_pressed->code == sf::Keyboard::Key::D) {
            if (!player.jump_animation_playing) {
                player.setWalk();
            }

            control_speed.x = 300.f;
            player.flip = 1;
        }
        else if (key_pressed->code == sf::Keyboard::Key::A) {
            if (!player.jump_animation_playing) {
                player.setWalk();
            }

            control_speed.x = -300.f;
            player.flip = -1;
        }
        else if (key_pressed->code == sf::Keyboard::Key::E) {
            if (pick_up_key_buffer &&
                player.collision_box.findIntersection(box.collision_box)) {

                box.in_inventory = !box.in_inventory;
                pick_up_key_buffer = false;
            }
        }
        else if (key_pressed->code == sf::Keyboard::Key::Space) {
            if (player.grounded) {
                player.velocity.y = -800.f;
                player.grounded = false;
                player.setJump();
            }
        }
    }

    if (const auto* key_released =
        event.getIf<sf::Event::KeyReleased>()) {

        if (key_released->code == sf::Keyboard::Key::E) {
            pick_up_key_buffer = true;
        }
    }
}

void PlayState::update(float delta_time) {
    if (!sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) &&
        !sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {

        control_speed.x = 0.f;

        if (!player.jump_animation_playing) {
            player.setIdle();
        }
    }

    player.velocity.x = control_speed.x;

    player.update(box, delta_time, tiles);
    player.animate(delta_time);
    box.update(delta_time, tiles);

    // If sprite is private, use player.getSprite() instead.
    sf::FloatRect player_bounds = player.sprite.getGlobalBounds();

    camera.setCenter({
        player_bounds.position.x + player_bounds.size.x / 2.f,
        player_bounds.position.y + player_bounds.size.y / 2.f
        });

    sf::Vector2f mouse_world = window.mapPixelToCoords(
        sf::Mouse::getPosition(window),
        camera
    );

    sf::Vector2f grid_position(
        std::floor(mouse_world.x / tile_size) * tile_size,
        std::floor(mouse_world.y / tile_size) * tile_size
    );

    tile_preview.setPosition(grid_position);

    sf::Vector2f mouse_screen = window.mapPixelToCoords(
        sf::Mouse::getPosition(window),
        window.getDefaultView()
    );

    ui.update(mouse_screen);
}

void PlayState::draw(sf::RenderWindow& window) {
    // World drawing: camera follows player.
    window.setView(camera);

    if (ui.tile_selection_screen) {
        window.draw(tile_preview);
    }

    player.draw(window);
    box.draw(window);

    for (const Tile& tile : tiles) {
        window.draw(tile.sprite);
    }

    // UI drawing: always fixed to the window.
    window.setView(window.getDefaultView());
    ui.draw(window);
}